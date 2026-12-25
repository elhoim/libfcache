/*
 * Library cache type test program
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
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fcache_test_libcdata.h"
#include "fcache_test_libcerror.h"
#include "fcache_test_libfcache.h"
#include "fcache_test_macros.h"
#include "fcache_test_memory.h"
#include "fcache_test_unused.h"

#include "../libfcache/libfcache_cache.h"

#if defined( HAVE_GNU_LD_WRAP )

int fcache_test_libcdata_array_get_entry_by_index_attempts_before_fail      = -1;
int fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail      = -1;
int fcache_test_libcdata_list_element_get_next_element_attempts_before_fail = -1;
int fcache_test_libcdata_list_element_get_value_attempts_before_fail        = -1;
int fcache_test_libcdata_list_free_attempts_before_fail                     = -1;
int fcache_test_libcdata_list_get_first_element_attempts_before_fail        = -1;
int fcache_test_libcdata_list_get_last_element_attempts_before_fail         = -1;
int fcache_test_libcdata_list_prepend_element_attempts_before_fail          = -1;
int fcache_test_libcdata_list_remove_element_attempts_before_fail           = -1;
int fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail  = -1;
int fcache_test_libfcache_cache_value_set_identifier_attempts_before_fail   = -1;

extern int __real_libcdata_array_get_entry_by_index(
            libcdata_array_t *array,
            int entry_index,
            intptr_t **entry,
            libcerror_error_t **error );

extern int __real_libcdata_array_set_entry_by_index(
            libcdata_array_t *array,
            int entry_index,
            intptr_t *entry,
            libcerror_error_t **error );

extern int __real_libcdata_list_element_get_next_element(
            libcdata_list_element_t *element,
            libcdata_list_element_t **next_element,
            libcerror_error_t **error );

extern int __real_libcdata_list_element_get_value(
            libcdata_list_element_t *element,
            intptr_t **value,
            libcerror_error_t **error );

extern int __real_libcdata_list_free(
            libcdata_list_t **list,
            int (*value_free_function)(
                   intptr_t **value,
                   libcerror_error_t **error ),
            libcerror_error_t **error );

extern int __real_libcdata_list_get_first_element(
            libcdata_list_t *list,
            libcdata_list_element_t **element,
            libcerror_error_t **error );

extern int __real_libcdata_list_get_last_element(
            libcdata_list_t *list,
            libcdata_list_element_t **element,
            libcerror_error_t **error );

extern int __real_libcdata_list_prepend_element(
            libcdata_list_t *list,
            libcdata_list_element_t *element,
            libcerror_error_t **error );

extern int __real_libcdata_list_remove_element(
            libcdata_list_t *list,
            libcdata_list_element_t *element_to_remove,
            libcerror_error_t **error );

extern int __real_libfcache_cache_value_set_cache_index(
            libfcache_cache_value_t *cache_value,
            int cache_index,
            libcerror_error_t **error );

extern int __real_libfcache_cache_value_set_identifier(
            libfcache_cache_value_t *cache_value,
            int file_index,
            off64_t offset,
            int64_t timestamp,
            libcerror_error_t **error );

/* Custom libcdata_array_get_entry_by_index for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_array_get_entry_by_index(
     libcdata_array_t *array,
     int entry_index,
     intptr_t **entry,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_array_get_entry_by_index_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_array_get_entry_by_index_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libcdata_array_get_entry_by_index_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_array_get_entry_by_index_attempts_before_fail--;
	}
	result = __real_libcdata_array_get_entry_by_index(
	          array,
	          entry_index,
	          entry,
	          error );

	return( result );
}

/* Custom libcdata_array_set_entry_by_index for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_array_set_entry_by_index(
     libcdata_array_t *array,
     int entry_index,
     intptr_t *entry,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail--;
	}
	result = __real_libcdata_array_set_entry_by_index(
	          array,
	          entry_index,
	          entry,
	          error );

	return( result );
}

/* Custom libcdata_list_element_get_next_element for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_list_element_get_next_element(
     libcdata_list_element_t *element,
     libcdata_list_element_t **next_element,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_list_element_get_next_element_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_list_element_get_next_element_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libcdata_list_element_get_next_element_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_list_element_get_next_element_attempts_before_fail--;
	}
	result = __real_libcdata_list_element_get_next_element(
	          element,
	          next_element,
	          error );

	return( result );
}

/* Custom libcdata_list_element_get_value for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_list_element_get_value(
     libcdata_list_element_t *element,
     intptr_t **value,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_list_element_get_value_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_list_element_get_value_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libcdata_list_element_get_value_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_list_element_get_value_attempts_before_fail--;
	}
	result = __real_libcdata_list_element_get_value(
	          element,
	          value,
	          error );

	return( result );
}

/* Custom libcdata_list_free for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_list_free(
     libcdata_list_t **list,
     int (*value_free_function)(
            intptr_t **value,
            libcerror_error_t **error ),
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_list_free_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_list_free_attempts_before_fail = -1;

		__real_libcdata_list_free(
		 list,
		 value_free_function,
		 NULL );

		return( -1 );
	}
	else if( fcache_test_libcdata_list_free_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_list_free_attempts_before_fail--;
	}
	result = __real_libcdata_list_free(
	          list,
	          value_free_function,
	          error );

	return( result );
}

/* Custom libcdata_list_get_first_element for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_list_get_first_element(
     libcdata_list_t *list,
     libcdata_list_element_t **element,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_list_get_first_element_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_list_get_first_element_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libcdata_list_get_first_element_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_list_get_first_element_attempts_before_fail--;
	}
	result = __real_libcdata_list_get_first_element(
	          list,
	          element,
	          error );

	return( result );
}

/* Custom libcdata_list_get_last_element for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_list_get_last_element(
     libcdata_list_t *list,
     libcdata_list_element_t **element,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_list_get_last_element_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_list_get_last_element_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libcdata_list_get_last_element_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_list_get_last_element_attempts_before_fail--;
	}
	result = __real_libcdata_list_get_last_element(
	          list,
	          element,
	          error );

	return( result );
}

/* Custom libcdata_list_prepend_element for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_list_prepend_element(
     libcdata_list_t *list,
     libcdata_list_element_t *element,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_list_prepend_element_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_list_prepend_element_attempts_before_fail = -1;

		__real_libcdata_list_prepend_element(
		 list,
		 element,
		 NULL );

		return( -1 );
	}
	else if( fcache_test_libcdata_list_prepend_element_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_list_prepend_element_attempts_before_fail--;
	}
	result = __real_libcdata_list_prepend_element(
	          list,
	          element,
	          error );

	return( result );
}

/* Custom libcdata_list_remove_element for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libcdata_list_remove_element(
     libcdata_list_t *list,
     libcdata_list_element_t *element_to_remove,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libcdata_list_remove_element_attempts_before_fail == 0 )
	{
		fcache_test_libcdata_list_remove_element_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libcdata_list_remove_element_attempts_before_fail > 0 )
	{
		fcache_test_libcdata_list_remove_element_attempts_before_fail--;
	}
	result = __real_libcdata_list_remove_element(
	          list,
	          element_to_remove,
	          error );

	return( result );
}

/* Custom libfcache_cache_value_set_cache_index for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libfcache_cache_value_set_cache_index(
     libfcache_cache_value_t *cache_value,
     int cache_index,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail == 0 )
	{
		fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail > 0 )
	{
		fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail--;
	}
	result = __real_libfcache_cache_value_set_cache_index(
	          cache_value,
	          cache_index,
	          error );

	return( result );
}

/* Custom libfcache_cache_value_set_identifier for testing error cases
 * Returns 1 if successful or -1 on error
 */
int __wrap_libfcache_cache_value_set_identifier(
     libfcache_cache_value_t *cache_value,
     int file_index,
     off64_t offset,
     int64_t timestamp,
     libcerror_error_t **error )
{
	int result = 0;

	if( fcache_test_libfcache_cache_value_set_identifier_attempts_before_fail == 0 )
	{
		fcache_test_libfcache_cache_value_set_identifier_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_libfcache_cache_value_set_identifier_attempts_before_fail > 0 )
	{
		fcache_test_libfcache_cache_value_set_identifier_attempts_before_fail--;
	}
	result = __real_libfcache_cache_value_set_identifier(
	          cache_value,
	          file_index,
	          offset,
	          timestamp,
	          error );

	return( result );
}

#endif /* defined( HAVE_GNU_LD_WRAP ) */

int fcache_test_cache_value_free_function_return_value = 1;

/* Test value free function
 * Returns 1 if successful or -1 on error
 */
int fcache_test_cache_value_free_function(
     intptr_t **value FCACHE_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error FCACHE_TEST_ATTRIBUTE_UNUSED )
{
	FCACHE_TEST_UNREFERENCED_PARAMETER( value )
	FCACHE_TEST_UNREFERENCED_PARAMETER( error )

	return( fcache_test_cache_value_free_function_return_value );
}

/* Tests the libfcache_cache_initialize function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfcache_cache_t *cache        = NULL;
	int result                      = 0;

#if defined( HAVE_FCACHE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test libfcache_cache_initialize without entries
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_initialize(
	          NULL,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	cache = (libfcache_cache_t *) 0x12345678UL;

	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	cache = NULL;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_initialize(
	          &cache,
	          0,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_initialize(
	          &cache,
	          -1,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FCACHE_TEST_MEMORY )

	/* 1 fail in memory_allocate_structure
	 * 2 fail in libcdata_array_initialize
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfcache_cache_initialize with malloc failing
		 */
		fcache_test_malloc_attempts_before_fail = test_number;

		result = libfcache_cache_initialize(
		          &cache,
		          16,
		          &error );

		if( fcache_test_malloc_attempts_before_fail != -1 )
		{
			fcache_test_malloc_attempts_before_fail = -1;

			if( cache != NULL )
			{
				libfcache_cache_free(
				 &cache,
				 NULL );
			}
		}
		else
		{
			FCACHE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FCACHE_TEST_ASSERT_IS_NULL(
			 "cache",
			 cache );

			FCACHE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	/* 1 fail in memset after memory_allocate_structure
	 */
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libfcache_cache_initialize with memset failing
		 */
		fcache_test_memset_attempts_before_fail = test_number;

		result = libfcache_cache_initialize(
		          &cache,
		          16,
		          &error );

		if( fcache_test_memset_attempts_before_fail != -1 )
		{
			fcache_test_memset_attempts_before_fail = -1;

			if( cache != NULL )
			{
				libfcache_cache_free(
				 &cache,
				 NULL );
			}
		}
		else
		{
			FCACHE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FCACHE_TEST_ASSERT_IS_NULL(
			 "cache",
			 cache );

			FCACHE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FCACHE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_free function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_free(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error = NULL;
	libfcache_cache_t *cache = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_free(
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_free when freeing a cache value fails
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fcache_test_cache_value_free_function_return_value = -1;

	result = libfcache_cache_free(
	          &cache,
	          &error );

	fcache_test_cache_value_free_function_return_value = 1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GNU_LD_WRAP )

	/* Test libfcache_cache_free when libcdata_list_free fails
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fcache_test_libcdata_list_free_attempts_before_fail = 0;

	result = libfcache_cache_free(
	          &cache,
	          &error );

	fcache_test_libcdata_list_free_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_GNU_LD_WRAP ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_empty function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_empty(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error      = NULL;
	libfcache_cache_t *cache      = NULL;
	int number_of_cache_values    = 0;
	int result                    = 0;

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )
	libcdata_list_t *entries_list = NULL;
#endif

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_number_of_cache_values(
	          cache,
	          &number_of_cache_values,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "number_of_cache_values",
	 number_of_cache_values,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test cache empty
	 */
	result = libfcache_cache_empty(
	          cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_number_of_cache_values(
	          cache,
	          &number_of_cache_values,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "number_of_cache_values",
	 number_of_cache_values,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_empty(
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_empty when freeing a cache value fails
	 */
	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fcache_test_cache_value_free_function_return_value = -1;

	result = libfcache_cache_empty(
	          cache,
	          &error );

	fcache_test_cache_value_free_function_return_value = 1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )

	/* Test libfcache_cache_empty with missing entries list
	 */
	entries_list = ( (libfcache_internal_cache_t *) cache )->entries_list;

	( (libfcache_internal_cache_t *) cache )->entries_list = NULL;

	result = libfcache_cache_empty(
	          cache,
	          &error );

	( (libfcache_internal_cache_t *) cache )->entries_list = entries_list;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          NULL );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_clone function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_clone(
     void )
{
	libcerror_error_t *error             = NULL;
	libfcache_cache_t *destination_cache = NULL;
	libfcache_cache_t *source_cache      = NULL;
	int result                           = 0;

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )
	libcdata_array_t *entries_array      = NULL;
#endif

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &source_cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "source_cache",
	 source_cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfcache_cache_clone(
	          &destination_cache,
	          source_cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "destination_cache",
	 destination_cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_free(
	          &destination_cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "destination_cache",
	 destination_cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_clone(
	          &destination_cache,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "destination_cache",
	 destination_cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_clone(
	          NULL,
	          source_cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	destination_cache = (libfcache_cache_t *) 0x12345678UL;

	result = libfcache_cache_clone(
	          &destination_cache,
	          source_cache,
	          &error );

	destination_cache = NULL;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )

	/* Test libfcache_cache_clone with missing entries array
	 */
	entries_array = ( (libfcache_internal_cache_t *) source_cache )->entries_array;

	( (libfcache_internal_cache_t *) source_cache )->entries_array = NULL;

	result = libfcache_cache_clone(
	          &destination_cache,
	          source_cache,
	          &error );

	( (libfcache_internal_cache_t *) source_cache )->entries_array = entries_array;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "destination_cache",
	 destination_cache );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT ) */

#if defined( HAVE_FCACHE_TEST_MEMORY )

	/* Test libfcache_cache_clone with malloc failing
	 */
	fcache_test_malloc_attempts_before_fail = 0;

	result = libfcache_cache_clone(
	          &destination_cache,
	          source_cache,
	          &error );

	if( fcache_test_malloc_attempts_before_fail != -1 )
	{
		fcache_test_malloc_attempts_before_fail = -1;

		if( destination_cache != NULL )
		{
			libfcache_cache_free(
			 &destination_cache,
			 NULL );
		}
	}
	else
	{
		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "destination_cache",
		 destination_cache );

		FCACHE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

	/* Test libfcache_cache_clone with memcpy failing
	 */
	fcache_test_memcpy_attempts_before_fail = 0;

	result = libfcache_cache_clone(
	          &destination_cache,
	          source_cache,
	          &error );

	if( fcache_test_memcpy_attempts_before_fail != -1 )
	{
		fcache_test_memcpy_attempts_before_fail = -1;

		if( destination_cache != NULL )
		{
			libfcache_cache_free(
			 &destination_cache,
			 NULL );
		}
	}
	else
	{
		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "destination_cache",
		 destination_cache );

		FCACHE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_FCACHE_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &source_cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "source_cache",
	 source_cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_cache != NULL )
	{
		libfcache_cache_free(
		 &destination_cache,
		 NULL );
	}
	if( source_cache != NULL )
	{
		libfcache_cache_free(
		 &source_cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_resize function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_resize(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error             = NULL;
	libfcache_cache_t *cache             = NULL;
	libfcache_cache_value_t *cache_value = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test cache resize
	 */
	result = libfcache_cache_resize(
	          cache,
	          32,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test cache resize with a cache value present
	 */
	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_resize(
	          cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_index(
	          cache,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_resize(
	          NULL,
	          32,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_resize(
	          cache,
	          -1,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          NULL );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_get_number_of_entries function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_get_number_of_entries(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error = NULL;
	libfcache_cache_t *cache = NULL;
	int number_of_entries    = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfcache_cache_get_number_of_entries(
	          cache,
	          &number_of_entries,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 16 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_get_number_of_entries(
	          NULL,
	          &number_of_entries,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_get_number_of_entries(
	          cache,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          NULL );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_get_number_of_cache_values function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_get_number_of_cache_values(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error   = NULL;
	libfcache_cache_t *cache   = NULL;
	int number_of_cache_values = 0;
	int result                 = 0;

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfcache_cache_get_number_of_cache_values(
	          cache,
	          &number_of_cache_values,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "number_of_cache_values",
	 number_of_cache_values,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_get_number_of_cache_values(
	          NULL,
	          &number_of_cache_values,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_get_number_of_cache_values(
	          cache,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          NULL );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_clear_value_by_index function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_clear_value_by_index(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error = NULL;
	libfcache_cache_t *cache = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfcache_cache_clear_value_by_index(
	          cache,
	          0,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfcache_cache_clear_value_by_index(
	          NULL,
	          0,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_clear_value_by_index(
	          cache,
	          -1,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clear a cache value for an entry index that does not hold a cache value
	 */
	result = libfcache_cache_clear_value_by_index(
	          cache,
	          1,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_get_value_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_get_value_by_identifier(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error              = NULL;
	libfcache_cache_t *cache              = NULL;
	libfcache_cache_value_t *cache_value  = NULL;
	int result                            = 0;

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )
	libcdata_list_t *entries_list         = NULL;
	libcdata_list_element_t *list_element = NULL;
#endif

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          1,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	/* The value that was set first, is now the second element of the entries list
	 */
	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	/* The value that was set last, is the first element of the entries list
	 */
	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          1,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* A search for an identifier without a matching cache value, returns 0
	 */
	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          2,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* A search with a non-matching file index, returns 0
	 */
	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          1,
	          0,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* A search with a non-matching timestamp, returns 0
	 */
	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          1,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	cache_value = NULL;

	result = libfcache_cache_get_value_by_identifier(
	          NULL,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )

	/* Test libfcache_cache_get_value_by_identifier with missing entries list
	 */
	entries_list = ( (libfcache_internal_cache_t *) cache )->entries_list;

	( (libfcache_internal_cache_t *) cache )->entries_list = NULL;

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	( (libfcache_internal_cache_t *) cache )->entries_list = entries_list;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_get_value_by_identifier with a NULL list element value
	 */
	result = libcdata_list_prepend_value(
	          ( (libfcache_internal_cache_t *) cache )->entries_list,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	if( libcdata_list_get_first_element(
	     ( (libfcache_internal_cache_t *) cache )->entries_list,
	     &list_element,
	     NULL ) == 1 )
	{
		libcdata_list_remove_element(
		 ( (libfcache_internal_cache_t *) cache )->entries_list,
		 list_element,
		 NULL );

		libcdata_list_element_free(
		 &list_element,
		 NULL,
		 NULL );
	}
	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT ) */

#if defined( HAVE_GNU_LD_WRAP )

	/* Test libfcache_cache_get_value_by_identifier when libcdata_list_get_first_element fails
	 */
	fcache_test_libcdata_list_get_first_element_attempts_before_fail = 0;

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	fcache_test_libcdata_list_get_first_element_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_get_value_by_identifier when libcdata_list_element_get_value fails
	 */
	fcache_test_libcdata_list_element_get_value_attempts_before_fail = 0;

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	fcache_test_libcdata_list_element_get_value_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_get_value_by_identifier when libcdata_list_element_get_next_element fails
	 */
	fcache_test_libcdata_list_element_get_next_element_attempts_before_fail = 0;

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          2,
	          0,
	          &cache_value,
	          &error );

	fcache_test_libcdata_list_element_get_next_element_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_get_value_by_identifier when libcdata_list_remove_element fails
	 */
	fcache_test_libcdata_list_remove_element_attempts_before_fail = 0;

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	fcache_test_libcdata_list_remove_element_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_get_value_by_identifier when libcdata_list_prepend_element fails
	 */
	fcache_test_libcdata_list_prepend_element_attempts_before_fail = 0;

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	fcache_test_libcdata_list_prepend_element_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_GNU_LD_WRAP ) */

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_get_value_by_identifier function with a cache that uses the lookup table
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_get_value_by_identifier_with_lookup_table(
     void )
{
	uint8_t value_data[ 102 ];

	libcerror_error_t *error             = NULL;
	libfcache_cache_t *cache             = NULL;
	libfcache_cache_value_t *cache_value = NULL;
	intptr_t *value                      = NULL;
	int result                           = 0;
	int value_index                      = 0;

	/* Initialize test
	 */
	for( value_index = 0;
	     value_index < 102;
	     value_index++ )
	{
		value_data[ value_index ] = (uint8_t) value_index;
	}
	result = libfcache_cache_initialize(
	          &cache,
	          100,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Fill the cache and retrieve the first cache value after every change
	 */
	for( value_index = 0;
	     value_index < 100;
	     value_index++ )
	{
		result = libfcache_cache_set_value_by_identifier(
		          cache,
		          0,
		          (off64_t) value_index * 4096,
		          0,
		          (intptr_t *) &( value_data[ value_index ] ),
		          &fcache_test_cache_value_free_function,
		          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
		          &error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfcache_cache_get_value_by_identifier(
		          cache,
		          0,
		          0,
		          0,
		          &cache_value,
		          &error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfcache_cache_value_get_value(
		          cache_value,
		          &value,
		          &error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) *( (uint8_t *) value ),
		 0 );
	}
	/* Retrieve the cache values from last to first, so that the last is the least recently used
	 */
	for( value_index = 99;
	     value_index >= 0;
	     value_index-- )
	{
		result = libfcache_cache_get_value_by_identifier(
		          cache,
		          0,
		          (off64_t) value_index * 4096,
		          0,
		          &cache_value,
		          &error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfcache_cache_value_get_value(
		          cache_value,
		          &value,
		          &error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) *( (uint8_t *) value ),
		 value_index );
	}
	/* A search for an identifier without a matching cache value, returns 0
	 */
	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          1,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Setting another value replaces the least recently used cache value
	 */
	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          100 * 4096,
	          0,
	          (intptr_t *) &( value_data[ 100 ] ),
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          99 * 4096,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          98 * 4096,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_value_get_value(
	          cache_value,
	          &value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "value",
	 (int) *( (uint8_t *) value ),
	 98 );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          100 * 4096,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_value_get_value(
	          cache_value,
	          &value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "value",
	 (int) *( (uint8_t *) value ),
	 100 );

	/* Changing the identifier of a cache value changes the result of a search
	 */
	result = libfcache_cache_value_set_identifier(
	          cache_value,
	          0,
	          101 * 4096,
	          0,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          100 * 4096,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          101 * 4096,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_value_get_value(
	          cache_value,
	          &value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "value",
	 (int) *( (uint8_t *) value ),
	 100 );

	/* When an identifier is used more than once, the most recently used cache value is returned
	 */
	result = libfcache_cache_set_value_by_index(
	          cache,
	          50,
	          0,
	          101 * 4096,
	          0,
	          (intptr_t *) &( value_data[ 101 ] ),
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          50 * 4096,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          101 * 4096,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_value_get_value(
	          cache_value,
	          &value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "value",
	 (int) *( (uint8_t *) value ),
	 100 );

	/* Test after emptying the cache
	 */
	result = libfcache_cache_empty(
	          cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( value_index = 0;
	     value_index < 20;
	     value_index++ )
	{
		result = libfcache_cache_set_value_by_identifier(
		          cache,
		          0,
		          value_index,
		          0,
		          (intptr_t *) &( value_data[ value_index ] ),
		          &fcache_test_cache_value_free_function,
		          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
		          &error );

		FCACHE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FCACHE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_value_get_value(
	          cache_value,
	          &value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "value",
	 (int) *( (uint8_t *) value ),
	 0 );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_get_value_by_index function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_get_value_by_index(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error             = NULL;
	libfcache_cache_t *cache             = NULL;
	libfcache_cache_value_t *cache_value = NULL;
	int result                           = 0;

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfcache_cache_get_value_by_index(
	          cache,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	/* Retrieving an entry index without a cache value is also successful
	 */
	result = libfcache_cache_get_value_by_index(
	          cache,
	          1,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	cache_value = NULL;

	result = libfcache_cache_get_value_by_index(
	          NULL,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_get_value_by_index(
	          cache,
	          -1,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_get_value_by_index(
	          cache,
	          0,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_set_value_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_set_value_by_identifier(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error              = NULL;
	libfcache_cache_t *cache              = NULL;
	libfcache_cache_t *small_cache        = NULL;
	libfcache_cache_value_t *cache_value  = NULL;
	int number_of_cache_values            = 0;
	int result                            = 0;

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )
	intptr_t *original_value              = NULL;
	libcdata_array_t *entries_array       = NULL;
	libcdata_list_t *entries_list         = NULL;
	libcdata_list_element_t *list_element = NULL;
	int cache_index                       = 0;
#endif

#if defined( HAVE_FCACHE_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 2;
	int test_number                       = 0;
#endif

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases, interleaved with a value that is set by index,
	 * such that a new cache value is allocated to an already occupied
	 * entry index. The occupied cache value must be reused, not orphaned.
	 */
	result = libfcache_cache_set_value_by_index(
	          cache,
	          3,
	          0,
	          99,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          1,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          2,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          3,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_number_of_cache_values(
	          cache,
	          &number_of_cache_values,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "number_of_cache_values",
	 number_of_cache_values,
	 3 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          3,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cache_value = NULL;

	/* Test regular cases with a full cache.
	 * Once the cache is full, a newly set value is stored
	 * in the least recently used cache value
	 */
	result = libfcache_cache_initialize(
	          &small_cache,
	          2,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "small_cache",
	 small_cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          1,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          2,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_number_of_cache_values(
	          small_cache,
	          &number_of_cache_values,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "number_of_cache_values",
	 number_of_cache_values,
	 2 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* The least recently used value, was replaced
	 */
	result = libfcache_cache_get_value_by_identifier(
	          small_cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          small_cache,
	          0,
	          1,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          small_cache,
	          0,
	          2,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	/* Setting a value fails when the value free function of the
	 * replaced value fails
	 */
	fcache_test_cache_value_free_function_return_value = -1;

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          3,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_cache_value_free_function_return_value = 1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Setting the value succeeds once the value free function succeeds again
	 */
	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          3,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_GNU_LD_WRAP )

	/* Test libfcache_cache_set_value_by_identifier on a full cache when libcdata_list_get_last_element fails
	 */
	fcache_test_libcdata_list_get_last_element_attempts_before_fail = 0;

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          4,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_libcdata_list_get_last_element_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_GNU_LD_WRAP ) */

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )

	/* Test libfcache_cache_set_value_by_identifier on a full cache when the last list element value is NULL
	 */
	result = libcdata_list_get_last_element(
	          ( (libfcache_internal_cache_t *) small_cache )->entries_list,
	          &list_element,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "list_element",
	 list_element );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_list_element_get_value(
	          list_element,
	          &original_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "original_value",
	 original_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_list_element_set_value(
	          list_element,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          4,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	libcdata_list_element_set_value(
	 list_element,
	 original_value,
	 NULL );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_identifier on a full cache when the cache value has an out-of-bounds cache index
	 */
	result = libfcache_cache_value_get_cache_index(
	          (libfcache_cache_value_t *) original_value,
	          &cache_index,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_value_set_cache_index(
	          (libfcache_cache_value_t *) original_value,
	          -1,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          4,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	libfcache_cache_value_set_cache_index(
	 (libfcache_cache_value_t *) original_value,
	 cache_index,
	 NULL );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_identifier on a full cache when the array entry is NULL
	 */
	result = libcdata_array_set_entry_by_index(
	          ( (libfcache_internal_cache_t *) small_cache )->entries_array,
	          cache_index,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          4,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	libcdata_array_set_entry_by_index(
	 ( (libfcache_internal_cache_t *) small_cache )->entries_array,
	 cache_index,
	 original_value,
	 NULL );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_identifier on an empty 0-entry cache
	 */
	result = libfcache_cache_empty(
	          small_cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_array_resize(
	          ( (libfcache_internal_cache_t *) small_cache )->entries_array,
	          0,
	          NULL,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_set_value_by_identifier(
	          small_cache,
	          0,
	          4,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &small_cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "small_cache",
	 small_cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	cache_value = NULL;

	/* Test error cases
	 */
	result = libfcache_cache_set_value_by_identifier(
	          NULL,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          NULL,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT )

	/* Test libfcache_cache_set_value_by_identifier with missing entries array
	 */
	entries_array = ( (libfcache_internal_cache_t *) cache )->entries_array;

	( (libfcache_internal_cache_t *) cache )->entries_array = NULL;

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	( (libfcache_internal_cache_t *) cache )->entries_array = entries_array;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_identifier with missing entries list
	 */
	entries_list = ( (libfcache_internal_cache_t *) cache )->entries_list;

	( (libfcache_internal_cache_t *) cache )->entries_list = NULL;

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	( (libfcache_internal_cache_t *) cache )->entries_list = entries_list;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( __GNUC__ ) && !defined( LIBFCACHE_DLL_IMPORT ) */

#if defined( HAVE_GNU_LD_WRAP )

	/* Test libfcache_cache_set_value_by_identifier when libcdata_array_get_entry_by_index fails
	 */
	fcache_test_libcdata_array_get_entry_by_index_attempts_before_fail = 0;

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          4,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_libcdata_array_get_entry_by_index_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_identifier when libfcache_cache_value_set_cache_index fails
	 */
	result = libfcache_cache_empty(
	          cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail = 0;

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_identifier when libcdata_array_set_entry_by_index fails
	 */
	fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail = 0;

	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_GNU_LD_WRAP ) */

#if defined( HAVE_FCACHE_TEST_MEMORY )

	result = libfcache_cache_empty(
	          cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test libfcache_cache_set_value_by_identifier with malloc failing:
	 * 1 fail in libfcache_cache_value_initialize
	 * 2 fail in libcdata_list_prepend_value
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fcache_test_malloc_attempts_before_fail = test_number;

		result = libfcache_cache_set_value_by_identifier(
		          cache,
		          0,
		          0,
		          0,
		          (intptr_t *) value_data,
		          &fcache_test_cache_value_free_function,
		          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
		          &error );

		if( fcache_test_malloc_attempts_before_fail != -1 )
		{
			fcache_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FCACHE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FCACHE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	/* Setting and retrieving a value must still succeed after a failed allocation
	 */
	result = libfcache_cache_set_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          0,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FCACHE_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( small_cache != NULL )
	{
		libfcache_cache_free(
		 &small_cache,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfcache_cache_set_value_by_index function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_cache_set_value_by_index(
     void )
{
	uint8_t value_data[ 16 ];

	libcerror_error_t *error             = NULL;
	libfcache_cache_t *cache             = NULL;
	libfcache_cache_value_t *cache_value = NULL;
	int result                           = 0;

#if defined( HAVE_FCACHE_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 2;
	int test_number                      = 0;
#endif

	/* Initialize test
	 */
	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	/* Setting a value fails when the value free function of the
	 * replaced value fails
	 */
	fcache_test_cache_value_free_function_return_value = -1;

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_cache_value_free_function_return_value = 1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_set_value_by_index(
	          NULL,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          NULL,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfcache_cache_set_value_by_index(
	          cache,
	          -1,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GNU_LD_WRAP )

	/* Test libfcache_cache_set_value_by_index when libfcache_cache_value_set_cache_index fails
	 */
	fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail = 0;

	result = libfcache_cache_set_value_by_index(
	          cache,
	          1,
	          0,
	          1,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_libfcache_cache_value_set_cache_index_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_index when libcdata_array_set_entry_by_index fails
	 */
	fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail = 0;

	result = libfcache_cache_set_value_by_index(
	          cache,
	          1,
	          0,
	          1,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_libcdata_array_set_entry_by_index_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test libfcache_cache_set_value_by_index when libfcache_cache_value_set_identifier fails
	 */
	fcache_test_libfcache_cache_value_set_identifier_attempts_before_fail = 0;

	result = libfcache_cache_set_value_by_index(
	          cache,
	          0,
	          0,
	          0,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	fcache_test_libfcache_cache_value_set_identifier_attempts_before_fail = -1;

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_GNU_LD_WRAP ) */

#if defined( HAVE_FCACHE_TEST_MEMORY )

	/* Test libfcache_cache_set_value_by_index with malloc failing:
	 * 1 fail in libfcache_cache_value_initialize
	 * 2 fail in libcdata_list_prepend_value
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		fcache_test_malloc_attempts_before_fail = test_number;

		result = libfcache_cache_set_value_by_index(
		          cache,
		          1,
		          0,
		          1,
		          0,
		          (intptr_t *) value_data,
		          &fcache_test_cache_value_free_function,
		          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
		          &error );

		if( fcache_test_malloc_attempts_before_fail != -1 )
		{
			fcache_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FCACHE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FCACHE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	/* Setting and retrieving a value must still succeed after a failed allocation
	 */
	result = libfcache_cache_set_value_by_index(
	          cache,
	          1,
	          0,
	          1,
	          0,
	          (intptr_t *) value_data,
	          &fcache_test_cache_value_free_function,
	          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_get_value_by_identifier(
	          cache,
	          0,
	          1,
	          0,
	          &cache_value,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NOT_NULL(
	 "cache_value",
	 cache_value );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_FCACHE_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfcache_cache_free(
	          &cache,
	          &error );

	FCACHE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "cache",
	 cache );

	FCACHE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FCACHE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FCACHE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FCACHE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FCACHE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FCACHE_TEST_UNREFERENCED_PARAMETER( argc )
	FCACHE_TEST_UNREFERENCED_PARAMETER( argv )

	FCACHE_TEST_RUN(
	 "libfcache_cache_initialize",
	 fcache_test_cache_initialize );

	FCACHE_TEST_RUN(
	 "libfcache_cache_free",
	 fcache_test_cache_free );

	FCACHE_TEST_RUN(
	 "libfcache_cache_empty",
	 fcache_test_cache_empty );

	FCACHE_TEST_RUN(
	 "libfcache_cache_clone",
	 fcache_test_cache_clone );

	FCACHE_TEST_RUN(
	 "libfcache_cache_resize",
	 fcache_test_cache_resize );

	FCACHE_TEST_RUN(
	 "libfcache_cache_get_number_of_entries",
	 fcache_test_cache_get_number_of_entries );

	FCACHE_TEST_RUN(
	 "libfcache_cache_get_number_of_cache_values",
	 fcache_test_cache_get_number_of_cache_values );

	FCACHE_TEST_RUN(
	 "libfcache_cache_clear_value_by_index",
	 fcache_test_cache_clear_value_by_index );

	FCACHE_TEST_RUN(
	 "libfcache_cache_get_value_by_identifier",
	 fcache_test_cache_get_value_by_identifier );

	FCACHE_TEST_RUN(
	 "libfcache_cache_get_value_by_identifier_with_lookup_table",
	 fcache_test_cache_get_value_by_identifier_with_lookup_table );

	FCACHE_TEST_RUN(
	 "libfcache_cache_get_value_by_index",
	 fcache_test_cache_get_value_by_index );

	FCACHE_TEST_RUN(
	 "libfcache_cache_set_value_by_identifier",
	 fcache_test_cache_set_value_by_identifier );

	FCACHE_TEST_RUN(
	 "libfcache_cache_set_value_by_index",
	 fcache_test_cache_set_value_by_index );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

