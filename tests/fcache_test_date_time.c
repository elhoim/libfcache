/*
 * Library date time functions test program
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

#if defined( HAVE_GNU_DL_DLSYM )
#if !defined( __USE_GNU )
#define __USE_GNU
#define FCACHE_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( FCACHE_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef FCACHE_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) */

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) && !defined( __CYGWIN__ )
#define HAVE_FCACHE_TEST_FUNCTION_HOOK	1
#endif

#include "fcache_test_libcerror.h"
#include "fcache_test_libfcache.h"
#include "fcache_test_macros.h"
#include "fcache_test_unused.h"

#if defined( HAVE_FCACHE_TEST_FUNCTION_HOOK )

#if defined( HAVE_CLOCK_GETTIME )

static int (*fcache_test_real_clock_gettime)(clockid_t, struct timespec *) = NULL;

int fcache_test_clock_gettime_attempts_before_fail                         = -1;

/* Custom clock_gettime for testing error cases
 * Returns 0 if successful or -1 on error
 */
int clock_gettime(
     clockid_t clock_id,
     struct timespec *time_structure )
{
	int result = 0;

	if( fcache_test_real_clock_gettime == NULL )
	{
		fcache_test_real_clock_gettime = dlsym(
		                                  RTLD_NEXT,
		                                  "clock_gettime" );

		if( fcache_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( fcache_test_clock_gettime_attempts_before_fail == 0 )
	{
		fcache_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( fcache_test_clock_gettime_attempts_before_fail > 0 )
	{
		fcache_test_clock_gettime_attempts_before_fail--;
	}
	result = fcache_test_real_clock_gettime(
	          clock_id,
	          time_structure );

	return( result );
}

#else

static time_t (*fcache_test_real_time)(time_t *) = NULL;

int fcache_test_time_attempts_before_fail        = -1;

/* Custom time for testing error cases
 * Returns the time or -1 on error
 */
time_t time(
        time_t *tloc )
{
	time_t result_time = 0;

	if( fcache_test_real_time == NULL )
	{
		fcache_test_real_time = dlsym(
		                         RTLD_NEXT,
		                         "time" );

		if( fcache_test_real_time == NULL )
		{
			return( (time_t) -1 );
		}
	}
	if( fcache_test_time_attempts_before_fail == 0 )
	{
		fcache_test_time_attempts_before_fail = -1;

		return( (time_t) -1 );
	}
	else if( fcache_test_time_attempts_before_fail > 0 )
	{
		fcache_test_time_attempts_before_fail--;
	}
	result_time = fcache_test_real_time(
	               tloc );

	return( result_time );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#endif /* defined( HAVE_FCACHE_TEST_FUNCTION_HOOK ) */

#if !defined( LIBFCACHE_DLL_IMPORT )

/* Tests the libfcache_date_time_get_timestamp function
 * Returns 1 if successful or 0 if not
 */
int fcache_test_date_time_get_timestamp(
     void )
{
	libcerror_error_t *error = NULL;
	int64_t timestamp        = 0;
	int result               = 0;

	result = libfcache_date_time_get_timestamp(
	          &timestamp,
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
	result = libfcache_date_time_get_timestamp(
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

#if defined( HAVE_FCACHE_TEST_FUNCTION_HOOK )

#if defined( HAVE_CLOCK_GETTIME )
	/* Test libfcache_date_time_get_timestamp with clock_gettime failing
	 */
	fcache_test_clock_gettime_attempts_before_fail = 0;
#else
	/* Test libfcache_date_time_get_timestamp with time failing
	 */
	fcache_test_time_attempts_before_fail = 0;
#endif

	result = libfcache_date_time_get_timestamp(
	          &timestamp,
	          &error );

#if defined( HAVE_CLOCK_GETTIME )
	if( fcache_test_clock_gettime_attempts_before_fail != -1 )
	{
		fcache_test_clock_gettime_attempts_before_fail = -1;
	}
#else
	if( fcache_test_time_attempts_before_fail != -1 )
	{
		fcache_test_time_attempts_before_fail = -1;
	}
#endif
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
#endif /* defined( HAVE_FCACHE_TEST_FUNCTION_HOOK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* !defined( LIBFCACHE_DLL_IMPORT ) */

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

#if !defined( LIBFCACHE_DLL_IMPORT )

	FCACHE_TEST_RUN(
	 "libfcache_date_time_get_timestamp",
	 fcache_test_date_time_get_timestamp );

#endif /* !defined( LIBFCACHE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

