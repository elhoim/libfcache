/*
 * The cache functions
 *
 * Copyright (C) 2010-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <memory.h>
#include <types.h>

#include "libfcache_cache.h"
#include "libfcache_cache_value.h"
#include "libfcache_definitions.h"
#include "libfcache_libcdata.h"
#include "libfcache_libcerror.h"
#include "libfcache_types.h"

/* Retrieves the index of the lookup table slot for the file index, offset and timestamp
 * Returns the lookup table index
 */
uint32_t libfcache_internal_cache_get_lookup_table_index(
          libfcache_internal_cache_t *internal_cache,
          int file_index,
          off64_t offset,
          int64_t timestamp )
{
	uint64_t hash_value = 0;

	hash_value  = (uint64_t) offset ^ (uint64_t) timestamp;
	hash_value ^= hash_value >> 32;
	hash_value += (uint32_t) file_index;
	hash_value *= 0x9e3779b1UL;

	return( (uint32_t) ( hash_value >> 14 ) & ( (uint32_t) internal_cache->lookup_table_size - 1 ) );
}

/* Rebuilds the lookup table from the entries list
 * Returns 1 if successful or -1 on error
 */
int libfcache_internal_cache_rebuild_lookup_table(
     libfcache_internal_cache_t *internal_cache,
     int number_of_cache_values,
     libcerror_error_t **error )
{
	libcdata_list_element_t *list_element                  = NULL;
	libfcache_internal_cache_value_t *internal_cache_value = NULL;
	static char *function                                  = "libfcache_internal_cache_rebuild_lookup_table";
	void *reallocation                                     = NULL;
	uint32_t lookup_table_index                            = 0;
	int lookup_table_size                                  = 64;

	if( internal_cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	if( ( number_of_cache_values < 0 )
	 || ( number_of_cache_values > ( INT_MAX / 4 ) ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid number of cache values value out of bounds.",
		 function );

		return( -1 );
	}
	/* Leave room for the number of cache values to double before the lookup table needs to grow
	 */
	while( lookup_table_size < ( number_of_cache_values * 2 ) )
	{
		lookup_table_size *= 2;
	}
	if( lookup_table_size > internal_cache->lookup_table_size )
	{
		reallocation = memory_reallocate(
		                internal_cache->lookup_table,
		                sizeof( libfcache_internal_cache_value_t * ) * lookup_table_size );

		if( reallocation == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_MEMORY,
			 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
			 "%s: unable to resize lookup table.",
			 function );

			return( -1 );
		}
		internal_cache->lookup_table      = (libfcache_internal_cache_value_t **) reallocation;
		internal_cache->lookup_table_size = lookup_table_size;
	}
	/* The lookup table cannot be used until it has been filled successfully
	 */
	internal_cache->rebuild_lookup_table = 1;

	if( memory_set(
	     internal_cache->lookup_table,
	     0,
	     sizeof( libfcache_internal_cache_value_t * ) * internal_cache->lookup_table_size ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear lookup table.",
		 function );

		return( -1 );
	}
	/* Add the cache values from last to first so that, if an identifier is used more than once,
	 * the cache value closest to the start of the entries list is found first
	 */
	if( libcdata_list_get_last_element(
	     internal_cache->entries_list,
	     &list_element,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve last list element.",
		 function );

		return( -1 );
	}
	while( list_element != NULL )
	{
		if( libcdata_list_element_get_value(
		     list_element,
		     (intptr_t **) &internal_cache_value,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve cache value from list element.",
			 function );

			return( -1 );
		}
		lookup_table_index = libfcache_internal_cache_get_lookup_table_index(
		                      internal_cache,
		                      internal_cache_value->file_index,
		                      internal_cache_value->offset,
		                      internal_cache_value->timestamp );

		internal_cache_value->list_element         = list_element;
		internal_cache_value->next_lookup_value    = internal_cache->lookup_table[ lookup_table_index ];
		internal_cache_value->rebuild_lookup_table = &( internal_cache->rebuild_lookup_table );

		internal_cache->lookup_table[ lookup_table_index ] = internal_cache_value;

		if( libcdata_list_element_get_previous_element(
		     list_element,
		     &list_element,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve previous list element.",
			 function );

			return( -1 );
		}
	}
	internal_cache->rebuild_lookup_table = 0;

	return( 1 );
}

/* Retrieves the first list element that matches the file index, offset and timestamp from the lookup table
 * Returns 1 if successful, 0 if no such value or -1 on error
 */
int libfcache_internal_cache_get_list_element_by_identifier(
     libfcache_internal_cache_t *internal_cache,
     int number_of_cache_values,
     int file_index,
     off64_t offset,
     int64_t timestamp,
     libcdata_list_element_t **list_element,
     libcerror_error_t **error )
{
	libfcache_internal_cache_value_t *internal_cache_value = NULL;
	static char *function                                  = "libfcache_internal_cache_get_list_element_by_identifier";
	uint32_t lookup_table_index                            = 0;

	if( internal_cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	if( list_element == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid list element.",
		 function );

		return( -1 );
	}
	*list_element = NULL;

	if( ( internal_cache->rebuild_lookup_table != 0 )
	 || ( number_of_cache_values > internal_cache->lookup_table_size ) )
	{
		if( libfcache_internal_cache_rebuild_lookup_table(
		     internal_cache,
		     number_of_cache_values,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to rebuild lookup table.",
			 function );

			return( -1 );
		}
	}
	lookup_table_index = libfcache_internal_cache_get_lookup_table_index(
	                      internal_cache,
	                      file_index,
	                      offset,
	                      timestamp );

	internal_cache_value = internal_cache->lookup_table[ lookup_table_index ];

	while( internal_cache_value != NULL )
	{
		if( ( internal_cache_value->file_index == file_index )
		 && ( internal_cache_value->offset == offset )
		 && ( internal_cache_value->timestamp == timestamp ) )
		{
			*list_element = internal_cache_value->list_element;

			return( 1 );
		}
		internal_cache_value = internal_cache_value->next_lookup_value;
	}
	return( 0 );
}

/* Sets the identifier of a cache value and updates the lookup table accordingly
 * The list element should be the first or last element of the entries list
 * or NULL if the position of the cache value in the entries list is not known
 * Returns 1 if successful or -1 on error
 */
int libfcache_internal_cache_set_value_identifier(
     libfcache_internal_cache_t *internal_cache,
     libcdata_list_element_t *list_element,
     libfcache_cache_value_t *cache_value,
     int file_index,
     off64_t offset,
     int64_t timestamp,
     libcerror_error_t **error )
{
	libcdata_list_element_t *first_element                 = NULL;
	libfcache_internal_cache_value_t **lookup_value        = NULL;
	libfcache_internal_cache_value_t *internal_cache_value = NULL;
	static char *function                                  = "libfcache_internal_cache_set_value_identifier";
	uint32_t lookup_table_index                            = 0;

	if( internal_cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache_value = (libfcache_internal_cache_value_t *) cache_value;

	if( list_element == NULL )
	{
		internal_cache->rebuild_lookup_table = 1;
	}
	if( ( internal_cache->rebuild_lookup_table == 0 )
	 && ( internal_cache_value->rebuild_lookup_table != NULL ) )
	{
		lookup_table_index = libfcache_internal_cache_get_lookup_table_index(
		                      internal_cache,
		                      internal_cache_value->file_index,
		                      internal_cache_value->offset,
		                      internal_cache_value->timestamp );

		lookup_value = &( internal_cache->lookup_table[ lookup_table_index ] );

		while( ( *lookup_value != NULL )
		    && ( *lookup_value != internal_cache_value ) )
		{
			lookup_value = &( ( *lookup_value )->next_lookup_value );
		}
		if( *lookup_value == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
			 "%s: missing cache value in lookup table.",
			 function );

			goto on_error;
		}
		*lookup_value = internal_cache_value->next_lookup_value;

		internal_cache_value->rebuild_lookup_table = NULL;
	}
	if( libfcache_cache_value_set_identifier(
	     cache_value,
	     file_index,
	     offset,
	     timestamp,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set identifier in cache value.",
		 function );

		goto on_error;
	}
	if( internal_cache->rebuild_lookup_table == 0 )
	{
		if( libcdata_list_get_first_element(
		     internal_cache->entries_list,
		     &first_element,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve first list element.",
			 function );

			goto on_error;
		}
		lookup_table_index = libfcache_internal_cache_get_lookup_table_index(
		                      internal_cache,
		                      file_index,
		                      offset,
		                      timestamp );

		lookup_value = &( internal_cache->lookup_table[ lookup_table_index ] );

		/* Maintain the order of the entries list for cache values with the same identifier
		 */
		if( list_element != first_element )
		{
			while( *lookup_value != NULL )
			{
				lookup_value = &( ( *lookup_value )->next_lookup_value );
			}
		}
		internal_cache_value->list_element         = list_element;
		internal_cache_value->next_lookup_value    = *lookup_value;
		internal_cache_value->rebuild_lookup_table = &( internal_cache->rebuild_lookup_table );

		*lookup_value = internal_cache_value;
	}
	return( 1 );

on_error:
	internal_cache->rebuild_lookup_table = 1;

	return( -1 );
}

/* Creates a cache
 * Make sure the value cache is referencing, is set to NULL
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_initialize(
     libfcache_cache_t **cache,
     int maximum_cache_entries,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_initialize";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	if( *cache != NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET,
		 "%s: invalid cache value already set.",
		 function );

		return( -1 );
	}
	if( maximum_cache_entries <= 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_ZERO_OR_LESS,
		 "%s: invalid maximum cache entries value zero or less.",
		 function );

		return( -1 );
	}
	internal_cache = memory_allocate_structure(
	                  libfcache_internal_cache_t );

	if( internal_cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create cache.",
		 function );

		goto on_error;
	}
	if( memory_set(
	     internal_cache,
	     0,
	     sizeof( libfcache_internal_cache_t ) ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_SET_FAILED,
		 "%s: unable to clear cache.",
		 function );

		memory_free(
		 internal_cache );

		return( -1 );
	}
	if( libcdata_array_initialize(
	     &( internal_cache->entries_array ),
	     maximum_cache_entries,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create entries array.",
		 function );

		goto on_error;
	}
	if( libcdata_list_initialize(
	     &( internal_cache->entries_list ),
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create entries list.",
		 function );

		goto on_error;
	}
	internal_cache->rebuild_lookup_table = 1;

	*cache = (libfcache_cache_t *) internal_cache;

	return( 1 );

on_error:
	if( internal_cache != NULL )
	{
		if( internal_cache->entries_array != NULL )
		{
			libcdata_array_free(
			 &( internal_cache->entries_array ),
			 NULL,
			 NULL );
		}
		memory_free(
		 internal_cache );
	}
	return( -1 );
}

/* Frees a cache
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_free(
     libfcache_cache_t **cache,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_free";
	int result                                 = 1;

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	if( *cache != NULL )
	{
		internal_cache = (libfcache_internal_cache_t *) *cache;
		*cache         = NULL;

		if( libcdata_list_free(
		     &( internal_cache->entries_list ),
		     NULL,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
			 "%s: unable to free the entries list.",
			 function );

			result = -1;
		}
		if( libcdata_array_free(
		     &( internal_cache->entries_array ),
		     (int (*)(intptr_t **, libcerror_error_t **)) &libfcache_cache_value_free,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
			 "%s: unable to free the entries array.",
			 function );

			result = -1;
		}
		if( internal_cache->lookup_table != NULL )
		{
			memory_free(
			 internal_cache->lookup_table );
		}
		memory_free(
		 internal_cache );
	}
	return( result );
}

/* Empties the cache
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_empty(
     libfcache_cache_t *cache,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_empty";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_list_empty(
	     internal_cache->entries_list,
	     NULL,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to empty entries list.",
		 function );

		return( -1 );
	}
	if( libcdata_array_clear(
	     internal_cache->entries_array,
	     (int (*)(intptr_t **, libcerror_error_t **)) &libfcache_cache_value_free,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to clear entries array.",
		 function );

		return( -1 );
	}
	internal_cache->number_of_cache_values = 0;
	internal_cache->rebuild_lookup_table   = 1;

	return( 1 );
}

/* Clones (duplicates) the cache, not the cache values
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_clone(
     libfcache_cache_t **destination_cache,
     libfcache_cache_t *source_cache,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_source_cache = NULL;
	static char *function                             = "libfcache_cache_clone";
	int number_of_cache_entries                       = 0;

	if( destination_cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid destination cache.",
		 function );

		return( -1 );
	}
	if( *destination_cache != NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET,
		 "%s: destination cache already set.",
		 function );

		return( -1 );
	}
	if( source_cache == NULL )
	{
		*destination_cache = NULL;

		return( 1 );
	}
	internal_source_cache = (libfcache_internal_cache_t *) source_cache;

	if( libcdata_array_get_number_of_entries(
	     internal_source_cache->entries_array,
	     &number_of_cache_entries,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of cache entries from source entries array.",
		 function );

		return( -1 );
	}
	if( libfcache_cache_initialize(
	     destination_cache,
	     number_of_cache_entries,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create destination cache.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Resizes the cache
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_resize(
     libfcache_cache_t *cache,
     int maximum_cache_entries,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_resize";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_array_resize(
	     internal_cache->entries_array,
	     maximum_cache_entries,
	     (int (*)(intptr_t **, libcerror_error_t **)) &libfcache_cache_value_free,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_RESIZE_FAILED,
		 "%s: unable to resize entries array.",
		 function );

		return( -1 );
	}
	internal_cache->rebuild_lookup_table = 1;

	return( 1 );
}

/* Retrieves the number of entries of the cache
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_get_number_of_entries(
     libfcache_cache_t *cache,
     int *number_of_entries,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_get_number_of_entries";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_array_get_number_of_entries(
	     internal_cache->entries_array,
	     number_of_entries,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of entries from entries array.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Retrieves the number of cache values
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_get_number_of_cache_values(
     libfcache_cache_t *cache,
     int *number_of_cache_values,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_get_number_of_cache_values";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_list_get_number_of_elements(
	     internal_cache->entries_list,
	     number_of_cache_values,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of elements from entries list.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Clears the cache value for the specific index
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_clear_value_by_index(
     libfcache_cache_t *cache,
     int cache_entry_index,
     libcerror_error_t **error )
{
	libfcache_cache_value_t *cache_value       = NULL;
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_clear_value_by_index";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_array_get_entry_by_index(
	     internal_cache->entries_array,
	     cache_entry_index,
	     (intptr_t **) &cache_value,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve cache value: %d from entries array.",
		 function,
		 cache_entry_index );

		return( -1 );
	}
	if( libfcache_cache_value_clear(
	     cache_value,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to clear cache value.",
		 function );

		return( -1 );
	}
	return( 1 );
}

/* Retrieves the cache value that matches the file index, offset and timestamp
 * Returns 1 if successful, 0 if no such value or -1 on error
 */
int libfcache_cache_get_value_by_identifier(
     libfcache_cache_t *cache,
     int file_index,
     off64_t offset,
     int64_t timestamp,
     libfcache_cache_value_t **cache_value,
     libcerror_error_t **error )
{
	libcdata_list_element_t *list_element      = NULL;
	libfcache_cache_value_t *safe_cache_value  = NULL;
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_get_value_by_identifier";
	off64_t cache_value_offset                 = 0;
	int64_t cache_value_timestamp              = 0;
	int cache_value_file_index                 = 0;
	int number_of_cache_values                 = 0;
	int result                                 = 0;

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( cache_value == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache value.",
		 function );

		return( -1 );
	}
	*cache_value = NULL;

	if( libcdata_list_get_number_of_elements(
	     internal_cache->entries_list,
	     &number_of_cache_values,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of elements from entries list.",
		 function );

		return( -1 );
	}
	if( number_of_cache_values > LIBFCACHE_MAXIMUM_NUMBER_OF_SCANNED_VALUES )
	{
		if( libfcache_internal_cache_get_list_element_by_identifier(
		     internal_cache,
		     number_of_cache_values,
		     file_index,
		     offset,
		     timestamp,
		     &list_element,
		     error ) == -1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve list element from lookup table.",
			 function );

			return( -1 );
		}
	}
	else if( libcdata_list_get_first_element(
	     internal_cache->entries_list,
	     &list_element,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve first list element.",
		 function );

		return( -1 );
	}
	while( list_element != NULL )
	{
		if( libcdata_list_element_get_value(
		     list_element,
		     (intptr_t **) &safe_cache_value,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve cache value from list element.",
			 function );

			return( -1 );
		}
		if( libfcache_cache_value_get_identifier(
		     safe_cache_value,
		     &cache_value_file_index,
		     &cache_value_offset,
		     &cache_value_timestamp,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve cache value identifier.",
			 function );

			return( -1 );
		}
		if( ( cache_value_file_index == file_index )
		 && ( cache_value_offset == offset )
		 && ( cache_value_timestamp == timestamp ) )
		{
			result = 1;

			break;
		}
		if( libcdata_list_element_get_next_element(
		     list_element,
		     &list_element,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve next list element.",
			 function );

			return( -1 );
		}
	}
	if( ( result != 0 )
	 && ( number_of_cache_values > 0 ) )
	{
		if( libcdata_list_remove_element(
		     internal_cache->entries_list,
		     list_element,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_REMOVE_FAILED,
			 "%s: unable to remove list element.",
			 function );

			return( -1 );
		}
		if( libcdata_list_prepend_element(
		     internal_cache->entries_list,
		     list_element,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
			 "%s: unable to prepend list element.",
			 function );

			return( -1 );
		}
		*cache_value = safe_cache_value;
	}
	return( result );
}

/* Retrieves the cache value for the specific index
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_get_value_by_index(
     libfcache_cache_t *cache,
     int cache_entry_index,
     libfcache_cache_value_t **cache_value,
     libcerror_error_t **error )
{
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_get_value_by_index";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_array_get_entry_by_index(
	     internal_cache->entries_array,
	     cache_entry_index,
	     (intptr_t **) cache_value,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve cache value: %d from entries array.",
		 function,
		 cache_entry_index );

		return( -1 );
	}
	return( 1 );
}

/* Sets the cache value for the file index, offset and timestamp
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_set_value_by_identifier(
     libfcache_cache_t *cache,
     int file_index,
     off64_t offset,
     int64_t timestamp,
     intptr_t *value,
     int (*value_free_function)(
            intptr_t **value,
            libcerror_error_t **error ),
     uint8_t flags,
     libcerror_error_t **error )
{
	libcdata_list_element_t *list_element      = NULL;
	libfcache_cache_value_t *cache_value       = NULL;
	libfcache_cache_value_t *last_cache_value  = NULL;
	libfcache_cache_value_t *safe_cache_value  = NULL;
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_set_value_by_identifier";
	int cache_entry_index                      = 0;
	int number_of_cache_entries                = 0;
	int number_of_cache_values                 = 0;

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_array_get_number_of_entries(
	     internal_cache->entries_array,
	     &number_of_cache_entries,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of cache entries from entries array.",
		 function );

		goto on_error;
	}
	if( libcdata_list_get_number_of_elements(
	     internal_cache->entries_list,
	     &number_of_cache_values,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of elements from entries list.",
		 function );

		goto on_error;
	}
	if( number_of_cache_values < number_of_cache_entries )
	{
		cache_entry_index = number_of_cache_values;

		if( libcdata_array_get_entry_by_index(
		     internal_cache->entries_array,
		     cache_entry_index,
		     (intptr_t **) &cache_value,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve cache value: %d from entries array.",
			 function,
			 cache_entry_index );

			goto on_error;
		}
		if( cache_value == NULL )
		{
			if( libfcache_cache_value_initialize(
			     &safe_cache_value,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
				 "%s: unable to create cache value.",
				 function );

				goto on_error;
			}
			if( libfcache_cache_value_set_cache_index(
			     safe_cache_value,
			     cache_entry_index,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
				 "%s: unable to set cache index in cache value.",
				 function );

				goto on_error;
			}
			if( libcdata_array_set_entry_by_index(
			     internal_cache->entries_array,
			     cache_entry_index,
			     (intptr_t *) safe_cache_value,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
				 "%s: unable to set cache value: %d in entries array.",
				 function,
				 cache_entry_index );

				goto on_error;
			}
			if( libcdata_list_prepend_value(
			     internal_cache->entries_list,
			     (intptr_t *) safe_cache_value,
			     error ) != 1 )
			{
				libcdata_array_set_entry_by_index(
				 internal_cache->entries_array,
				 cache_entry_index,
				 NULL,
				 NULL );

				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
				 "%s: unable to prepend cache value: %d to entries list.",
				 function,
				 cache_entry_index );

				goto on_error;
			}
			cache_value      = safe_cache_value;
			safe_cache_value = NULL;

			if( libcdata_list_get_first_element(
			     internal_cache->entries_list,
			     &list_element,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
				 "%s: unable to retrieve first list element.",
				 function );

				goto on_error;
			}
		}
	}
	else
	{
		if( libcdata_list_get_last_element(
		     internal_cache->entries_list,
		     &list_element,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve last list element.",
			 function );

			goto on_error;
		}
		if( libcdata_list_element_get_value(
		     list_element,
		     (intptr_t **) &cache_value,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve cache value from list element.",
			 function );

			goto on_error;
		}
		last_cache_value = cache_value;

		if( libfcache_cache_value_get_cache_index(
		     cache_value,
		     &cache_entry_index,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve cache index from cache value.",
			 function );

			goto on_error;
		}
		if( libcdata_array_get_entry_by_index(
		     internal_cache->entries_array,
		     cache_entry_index,
		     (intptr_t **) &cache_value,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve cache value: %d from entries array.",
			 function,
			 cache_entry_index );

			goto on_error;
		}
		/* Only use the position of the list element if it contains the cache value
		 */
		if( cache_value != last_cache_value )
		{
			list_element = NULL;
		}
	}
	if( libfcache_internal_cache_set_value_identifier(
	     internal_cache,
	     list_element,
	     cache_value,
	     file_index,
	     offset,
	     timestamp,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set identifier in cache value.",
		 function );

		goto on_error;
	}
	if( libfcache_cache_value_set_value(
	     cache_value,
	     value,
	     value_free_function,
	     flags,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set value in cache value.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( safe_cache_value != NULL )
	{
		libfcache_cache_value_free(
		 &safe_cache_value,
		 NULL );
	}
	return( -1 );
}

/* Sets the cache value for the specific index
 * Returns 1 if successful or -1 on error
 */
int libfcache_cache_set_value_by_index(
     libfcache_cache_t *cache,
     int cache_entry_index,
     int file_index,
     off64_t offset,
     int64_t timestamp,
     intptr_t *value,
     int (*value_free_function)(
            intptr_t **value,
            libcerror_error_t **error ),
     uint8_t flags,
     libcerror_error_t **error )
{
	libfcache_cache_value_t *cache_value       = NULL;
	libfcache_cache_value_t *safe_cache_value  = NULL;
	libfcache_internal_cache_t *internal_cache = NULL;
	static char *function                      = "libfcache_cache_set_value_by_index";

	if( cache == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid cache.",
		 function );

		return( -1 );
	}
	internal_cache = (libfcache_internal_cache_t *) cache;

	if( libcdata_array_get_entry_by_index(
	     internal_cache->entries_array,
	     cache_entry_index,
	     (intptr_t **) &cache_value,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve cache value: %d from entries array.",
		 function,
		 cache_entry_index );

		goto on_error;
	}
	if( cache_value == NULL )
	{
		if( libfcache_cache_value_initialize(
		     &safe_cache_value,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
			 "%s: unable to create cache value.",
			 function );

			goto on_error;
		}
		if( libfcache_cache_value_set_cache_index(
		     safe_cache_value,
		     cache_entry_index,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to set cache index in cache value.",
			 function );

			goto on_error;
		}
		if( libcdata_array_set_entry_by_index(
		     internal_cache->entries_array,
		     cache_entry_index,
		     (intptr_t *) safe_cache_value,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to set cache value: %d in entries array.",
			 function,
			 cache_entry_index );

			goto on_error;
		}
		if( libcdata_list_prepend_value(
		     internal_cache->entries_list,
		     (intptr_t *) safe_cache_value,
		     error ) != 1 )
		{
			libcdata_array_set_entry_by_index(
			 internal_cache->entries_array,
			 cache_entry_index,
			 NULL,
			 NULL );

			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
			 "%s: unable to prepend cache value: %d to entries list.",
			 function,
			 cache_entry_index );

			goto on_error;
		}
		cache_value      = safe_cache_value;
		safe_cache_value = NULL;

		internal_cache->rebuild_lookup_table = 1;
	}
	if( libfcache_cache_value_set_value(
	     cache_value,
	     value,
	     value_free_function,
	     flags,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set value in cache value.",
		 function );

		goto on_error;
	}
	if( libfcache_cache_value_set_identifier(
	     cache_value,
	     file_index,
	     offset,
	     timestamp,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set identifier in cache value.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( safe_cache_value != NULL )
	{
		libfcache_cache_value_free(
		 &safe_cache_value,
		 NULL );
	}
	return( -1 );
}

