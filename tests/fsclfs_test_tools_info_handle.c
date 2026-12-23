/*
 * Tools info_handle type test program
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
#include <memory.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsclfs_test_getopt.h"
#include "fsclfs_test_libcerror.h"
#include "fsclfs_test_macros.h"
#include "fsclfs_test_memory.h"
#include "fsclfs_test_unused.h"

#include "../fsclfstools/info_handle.h"

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_FSCLFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			FSCLFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			FSCLFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSCLFS_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_signal_abort(
     const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test signal abort with an input file that is not open
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_signal_abort(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_open_input(
     const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "fsclfs_test_tools_info_handle_nonexistent.dat" ),
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening a file that does not exist
	 */
	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "fsclfs_test_tools_info_handle_nonexistent.dat" ),
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_close_input function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_close_input(
     const system_character_t *source )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_close_input(
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test closing an input file that is not open
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_store_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_store_fprint(
     const system_character_t *source )
{
	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_store_fprint(
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Redirect the notification stream to prevent output to stdout
	 */
	notify_stream = file_stream_open(
	                 "fsclfs_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	if( notify_stream == NULL )
	{
		return( 0 );
	}
	info_handle->notify_stream = notify_stream;

	/* Test printing a store that is not open
	 */
	result = info_handle_store_fprint(
	          info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_store_fprint(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_stream_close(
	     notify_stream ) != 0 )
	{
		return( 0 );
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_container_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_container_fprint(
     const system_character_t *source )
{
	FILE *notify_stream              = NULL;
	libfsclfs_container_t *container = NULL;
	info_handle_t *info_handle       = NULL;
	libcerror_error_t *error         = NULL;
	int number_of_containers         = 0;
	int result                       = 0;

	/* Test error cases
	 */
	result = info_handle_container_fprint(
	          NULL,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Redirect the notification stream to prevent output to stdout
	 */
	notify_stream = file_stream_open(
	                 "fsclfs_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	if( notify_stream == NULL )
	{
		return( 0 );
	}
	info_handle->notify_stream = notify_stream;

	/* Test printing a container that is not available
	 */
	result = info_handle_container_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsclfs_store_get_number_of_containers(
		          info_handle->input_store,
		          &number_of_containers,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( number_of_containers > 0 )
		{
			result = libfsclfs_store_get_container(
			          info_handle->input_store,
			          0,
			          &container,
			          &error );

			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSCLFS_TEST_ASSERT_IS_NOT_NULL(
			 "container",
			 container );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = info_handle_container_fprint(
			          info_handle,
			          container,
			          &error );

			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libfsclfs_container_free(
			          &container,
			          &error );

			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		result = info_handle_close_input(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_stream_close(
	     notify_stream ) != 0 )
	{
		return( 0 );
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_stream_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_info_handle_stream_fprint(
     const system_character_t *source )
{
	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libfsclfs_stream_t *stream = NULL;
	libcerror_error_t *error   = NULL;
	int number_of_streams      = 0;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_stream_fprint(
	          NULL,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Redirect the notification stream to prevent output to stdout
	 */
	notify_stream = file_stream_open(
	                 "fsclfs_test_tools_info_handle.log",
	                 FILE_STREAM_OPEN_WRITE );

	if( notify_stream == NULL )
	{
		return( 0 );
	}
	info_handle->notify_stream = notify_stream;

	/* Test printing a stream that is not available
	 */
	result = info_handle_stream_fprint(
	          info_handle,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	if( source != NULL )
	{
		result = info_handle_open_input(
		          info_handle,
		          source,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libfsclfs_store_get_number_of_streams(
		          info_handle->input_store,
		          &number_of_streams,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( number_of_streams > 0 )
		{
			result = libfsclfs_store_get_stream(
			          info_handle->input_store,
			          0,
			          &stream,
			          &error );

			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSCLFS_TEST_ASSERT_IS_NOT_NULL(
			 "stream",
			 stream );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = info_handle_stream_fprint(
			          info_handle,
			          stream,
			          &error );

			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libfsclfs_stream_free(
			          &stream,
			          &error );

			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		result = info_handle_close_input(
		          info_handle,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_stream_close(
	     notify_stream ) != 0 )
	{
		return( 0 );
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libfsclfs_stream_free(
		 &stream,
		 NULL );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	system_character_t *source = NULL;
	system_integer_t option    = 0;

	while( ( option = fsclfs_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}

	FSCLFS_TEST_RUN(
	 "info_handle_initialize",
	 fsclfs_test_tools_info_handle_initialize );

	FSCLFS_TEST_RUN(
	 "info_handle_free",
	 fsclfs_test_tools_info_handle_free );

	FSCLFS_TEST_RUN_WITH_ARGS(
	 "info_handle_signal_abort",
	 fsclfs_test_tools_info_handle_signal_abort,
	 source );

	FSCLFS_TEST_RUN_WITH_ARGS(
	 "info_handle_open_input",
	 fsclfs_test_tools_info_handle_open_input,
	 source );

	FSCLFS_TEST_RUN_WITH_ARGS(
	 "info_handle_close_input",
	 fsclfs_test_tools_info_handle_close_input,
	 source );

	FSCLFS_TEST_RUN_WITH_ARGS(
	 "info_handle_store_fprint",
	 fsclfs_test_tools_info_handle_store_fprint,
	 source );

	FSCLFS_TEST_RUN_WITH_ARGS(
	 "info_handle_container_fprint",
	 fsclfs_test_tools_info_handle_container_fprint,
	 source );

	FSCLFS_TEST_RUN_WITH_ARGS(
	 "info_handle_stream_fprint",
	 fsclfs_test_tools_info_handle_stream_fprint,
	 source );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

