/*
 * Library stream type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsclfs_test_libcerror.h"
#include "fsclfs_test_libfsclfs.h"
#include "fsclfs_test_macros.h"
#include "fsclfs_test_memory.h"
#include "fsclfs_test_unused.h"

#include "../libfsclfs/libfsclfs_stream.h"

/* Tests the libfsclfs_stream_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_stream_free(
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

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

/* Tests the libfsclfs_stream_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_initialize(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	int result                                       = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_initialize(
	          NULL,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	stream = (libfsclfs_stream_t *) 0x12345678UL;

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
	          &error );

	stream = NULL;

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          NULL,
	          stream_descriptor,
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

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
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

#if defined( HAVE_FSCLFS_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsclfs_stream_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_stream_initialize(
		          &stream,
		          (libfsclfs_internal_store_t *) store,
		          stream_descriptor,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libfsclfs_stream_free(
				 &stream,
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
			 "stream",
			 stream );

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
		/* Test libfsclfs_stream_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = libfsclfs_stream_initialize(
		          &stream,
		          (libfsclfs_internal_store_t *) store,
		          stream_descriptor,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libfsclfs_stream_free(
				 &stream,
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
			 "stream",
			 stream );

			FSCLFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_FSCLFS_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_stream_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_get_utf8_name_size(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	size_t utf8_string_size                          = 0;
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	/* Test regular cases
	 */
	stream_descriptor->name = (uint8_t *) memory_allocate(
	                                       sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor->name",
	 stream_descriptor->name );

	stream_descriptor->name_size = 8;

	stream_descriptor->name[ 0 ] = 0x78;
	stream_descriptor->name[ 1 ] = 0x00;
	stream_descriptor->name[ 2 ] = 0x79;
	stream_descriptor->name[ 3 ] = 0x00;
	stream_descriptor->name[ 4 ] = 0x7a;
	stream_descriptor->name[ 5 ] = 0x00;
	stream_descriptor->name[ 6 ] = 0x00;
	stream_descriptor->name[ 7 ] = 0x00;

	result = libfsclfs_stream_get_utf8_name_size(
	          stream,
	          &utf8_string_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 4 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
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

	result = libfsclfs_stream_get_utf8_name_size(
	          stream,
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

	memory_free(
	 stream_descriptor->name );

	stream_descriptor->name      = NULL;
	stream_descriptor->name_size = 0;

	result = libfsclfs_stream_get_utf8_name_size(
	          stream,
	          &utf8_string_size,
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

	/* Clean up
	 */
	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_stream_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_get_utf8_name(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint8_t utf8_name[ 16 ]                          = { 0 };
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	/* Test regular cases
	 */
	stream_descriptor->name = (uint8_t *) memory_allocate(
	                                       sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor->name",
	 stream_descriptor->name );

	stream_descriptor->name_size = 8;

	stream_descriptor->name[ 0 ] = 0x78;
	stream_descriptor->name[ 1 ] = 0x00;
	stream_descriptor->name[ 2 ] = 0x79;
	stream_descriptor->name[ 3 ] = 0x00;
	stream_descriptor->name[ 4 ] = 0x7a;
	stream_descriptor->name[ 5 ] = 0x00;
	stream_descriptor->name[ 6 ] = 0x00;
	stream_descriptor->name[ 7 ] = 0x00;

	result = libfsclfs_stream_get_utf8_name(
	          stream,
	          utf8_name,
	          sizeof( utf8_name ),
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_get_utf8_name(
	          NULL,
	          utf8_name,
	          sizeof( utf8_name ),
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

	result = libfsclfs_stream_get_utf8_name(
	          stream,
	          NULL,
	          sizeof( utf8_name ),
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

	result = libfsclfs_stream_get_utf8_name(
	          stream,
	          utf8_name,
	          0,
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

	memory_free(
	 stream_descriptor->name );

	stream_descriptor->name      = NULL;
	stream_descriptor->name_size = 0;

	result = libfsclfs_stream_get_utf8_name(
	          stream,
	          utf8_name,
	          sizeof( utf8_name ),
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

	/* Clean up
	 */
	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_stream_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_get_utf16_name_size(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	size_t utf16_string_size                         = 0;
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	/* Test regular cases
	 */
	stream_descriptor->name = (uint8_t *) memory_allocate(
	                                       sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor->name",
	 stream_descriptor->name );

	stream_descriptor->name_size = 8;

	stream_descriptor->name[ 0 ] = 0x78;
	stream_descriptor->name[ 1 ] = 0x00;
	stream_descriptor->name[ 2 ] = 0x79;
	stream_descriptor->name[ 3 ] = 0x00;
	stream_descriptor->name[ 4 ] = 0x7a;
	stream_descriptor->name[ 5 ] = 0x00;
	stream_descriptor->name[ 6 ] = 0x00;
	stream_descriptor->name[ 7 ] = 0x00;

	result = libfsclfs_stream_get_utf16_name_size(
	          stream,
	          &utf16_string_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 4 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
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

	result = libfsclfs_stream_get_utf16_name_size(
	          stream,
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

	memory_free(
	 stream_descriptor->name );

	stream_descriptor->name      = NULL;
	stream_descriptor->name_size = 0;

	result = libfsclfs_stream_get_utf16_name_size(
	          stream,
	          &utf16_string_size,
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

	/* Clean up
	 */
	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_stream_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_get_utf16_name(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint16_t utf16_name[ 16 ]                        = { 0 };
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	/* Test regular cases
	 */
	stream_descriptor->name = (uint8_t *) memory_allocate(
	                                       sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor->name",
	 stream_descriptor->name );

	stream_descriptor->name_size = 8;

	stream_descriptor->name[ 0 ] = 0x78;
	stream_descriptor->name[ 1 ] = 0x00;
	stream_descriptor->name[ 2 ] = 0x79;
	stream_descriptor->name[ 3 ] = 0x00;
	stream_descriptor->name[ 4 ] = 0x7a;
	stream_descriptor->name[ 5 ] = 0x00;
	stream_descriptor->name[ 6 ] = 0x00;
	stream_descriptor->name[ 7 ] = 0x00;

	result = libfsclfs_stream_get_utf16_name(
	          stream,
	          utf16_name,
	          16,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_get_utf16_name(
	          NULL,
	          utf16_name,
	          16,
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

	result = libfsclfs_stream_get_utf16_name(
	          stream,
	          NULL,
	          16,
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

	result = libfsclfs_stream_get_utf16_name(
	          stream,
	          utf16_name,
	          0,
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

	memory_free(
	 stream_descriptor->name );

	stream_descriptor->name      = NULL;
	stream_descriptor->name_size = 0;

	result = libfsclfs_stream_get_utf16_name(
	          stream,
	          utf16_name,
	          16,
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

	/* Clean up
	 */
	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_stream_get_base_lsn function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_get_base_lsn(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint64_t base_lsn                                = 0;
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	/* Test regular cases
	 */
	stream_descriptor->base_lsn = 28;

	result = libfsclfs_stream_get_base_lsn(
	          stream,
	          &base_lsn,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT64(
	 "base_lsn",
	 base_lsn,
	 (uint64_t) 28 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_get_base_lsn(
	          NULL,
	          &base_lsn,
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

	result = libfsclfs_stream_get_base_lsn(
	          stream,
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

	/* Clean up
	 */
	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_stream_get_last_lsn function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_get_last_lsn(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint64_t last_lsn                                = 0;
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	/* Test regular cases
	 */
	stream_descriptor->last_lsn = 77;

	result = libfsclfs_stream_get_last_lsn(
	          stream,
	          &last_lsn,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT64(
	 "last_lsn",
	 last_lsn,
	 (uint64_t) 77 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_get_last_lsn(
	          NULL,
	          &last_lsn,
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

	result = libfsclfs_stream_get_last_lsn(
	          stream,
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

	/* Clean up
	 */
	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_stream_get_record_by_lsn function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_stream_get_record_by_lsn(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_record_t *record                       = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	int result                                       = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "store",
	 store );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_initialize(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_initialize(
	          &stream,
	          (libfsclfs_internal_store_t *) store,
	          stream_descriptor,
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

	/* Test regular cases
	 */
	result = libfsclfs_stream_get_record_by_lsn(
	          stream,
	          0,
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_stream_get_record_by_lsn(
	          NULL,
	          0,
	          &record,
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

	( (libfsclfs_internal_stream_t *) stream )->stream_descriptor = NULL;

	result = libfsclfs_stream_get_record_by_lsn(
	          stream,
	          1,
	          &record,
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

	( (libfsclfs_internal_stream_t *) stream )->stream_descriptor = stream_descriptor;

	result = libfsclfs_stream_get_record_by_lsn(
	          stream,
	          0xffffffffUL,
	          &record,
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

	result = libfsclfs_stream_get_record_by_lsn(
	          stream,
	          1,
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

	record = (libfsclfs_record_t *) 0x12345678UL;

	result = libfsclfs_stream_get_record_by_lsn(
	          stream,
	          1,
	          &record,
	          &error );

	record = NULL;

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsclfs_stream_get_record_by_lsn(
	          stream,
	          0x10000UL,
	          &record,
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

	/* Clean up
	 */
	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_stream_descriptor_free(
	          &stream_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "stream_descriptor",
	 stream_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "store",
	 store );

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
	if( record != NULL )
	{
		libfsclfs_record_free(
		 &record,
		 NULL );
	}
	if( stream != NULL )
	{
		libfsclfs_stream_free(
		 &stream,
		 NULL );
	}
	if( stream_descriptor != NULL )
	{
		libfsclfs_stream_descriptor_free(
		 &stream_descriptor,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FSCLFS_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FSCLFS_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FSCLFS_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FSCLFS_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FSCLFS_TEST_UNREFERENCED_PARAMETER( argc )
	FSCLFS_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_initialize",
	 fsclfs_test_stream_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_free",
	 fsclfs_test_stream_free );

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_get_utf8_name_size",
	 fsclfs_test_stream_get_utf8_name_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_get_utf8_name",
	 fsclfs_test_stream_get_utf8_name );

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_get_utf16_name_size",
	 fsclfs_test_stream_get_utf16_name_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_get_utf16_name",
	 fsclfs_test_stream_get_utf16_name );

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_get_base_lsn",
	 fsclfs_test_stream_get_base_lsn );

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_get_last_lsn",
	 fsclfs_test_stream_get_last_lsn );

	FSCLFS_TEST_RUN(
	 "libfsclfs_stream_get_record_by_lsn",
	 fsclfs_test_stream_get_record_by_lsn );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

