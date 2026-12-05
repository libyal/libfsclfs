/*
 * Library container_descriptor type test program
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

#include "../libfsclfs/libfsclfs_container_descriptor.h"

uint8_t fsclfs_test_container_descriptor_data1[ 40 ] = {
	0x00, 0x00, 0xa0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

/* Tests the libfsclfs_container_descriptor_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_initialize(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	int result                                             = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                        = 1;
	int number_of_memset_fail_tests                        = 1;
	int test_number                                        = 0;
#endif

	/* Test regular cases
	 */
	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_container_descriptor_free(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_container_descriptor_initialize(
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

	container_descriptor = (libfsclfs_container_descriptor_t *) 0x12345678UL;

	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	container_descriptor = NULL;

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
		/* Test libfsclfs_container_descriptor_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_container_descriptor_initialize(
		          &container_descriptor,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( container_descriptor != NULL )
			{
				libfsclfs_container_descriptor_free(
				 &container_descriptor,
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
			 "container_descriptor",
			 container_descriptor );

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
		/* Test libfsclfs_container_descriptor_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = libfsclfs_container_descriptor_initialize(
		          &container_descriptor,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( container_descriptor != NULL )
			{
				libfsclfs_container_descriptor_free(
				 &container_descriptor,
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
			 "container_descriptor",
			 container_descriptor );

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
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_container_descriptor_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_container_descriptor_free(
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

/* Tests the libfsclfs_container_descriptor_read_data function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_read_data(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	int result                                             = 0;

	/* Initialize test
	 */
	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_container_descriptor_read_data(
	          container_descriptor,
	          fsclfs_test_container_descriptor_data1,
	          40,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "container_descriptor->file_size",
	 container_descriptor->file_size,
	 0x00a00000 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "container_descriptor->physical_number",
	 container_descriptor->physical_number,
	 0 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "container_descriptor->logical_number",
	 container_descriptor->logical_number,
	 4 );

	/* Test error cases
	 */
	result = libfsclfs_container_descriptor_read_data(
	          NULL,
	          fsclfs_test_container_descriptor_data1,
	          40,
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

	result = libfsclfs_container_descriptor_read_data(
	          container_descriptor,
	          NULL,
	          40,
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

	result = libfsclfs_container_descriptor_read_data(
	          container_descriptor,
	          fsclfs_test_container_descriptor_data1,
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

	result = libfsclfs_container_descriptor_read_data(
	          container_descriptor,
	          fsclfs_test_container_descriptor_data1,
	          (size_t) SSIZE_MAX + 1,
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
	result = libfsclfs_container_descriptor_free(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container_descriptor",
	 container_descriptor );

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
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_container_descriptor_get_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_get_size(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	size64_t size                                          = 0;
	int result                                             = 0;

	/* Initialize test
	 */
	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	container_descriptor->file_size = 0x00a00000;

	/* Test regular cases
	 */
	result = libfsclfs_container_descriptor_get_size(
	          container_descriptor,
	          &size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 0x00a00000 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_container_descriptor_get_size(
	          NULL,
	          &size,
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

	result = libfsclfs_container_descriptor_get_size(
	          container_descriptor,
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
	result = libfsclfs_container_descriptor_free(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container_descriptor",
	 container_descriptor );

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
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_container_descriptor_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_get_utf8_name_size(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	size_t utf8_string_size                                = 0;
	int result                                             = 0;

	/* Initialize test
	 */
	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	container_descriptor->name = (uint8_t *) memory_allocate(
	                                          sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor->name",
	 container_descriptor->name );

	container_descriptor->name_size = 8;

	container_descriptor->name[ 0 ] = 0x78;
	container_descriptor->name[ 1 ] = 0x00;
	container_descriptor->name[ 2 ] = 0x79;
	container_descriptor->name[ 3 ] = 0x00;
	container_descriptor->name[ 4 ] = 0x7a;
	container_descriptor->name[ 5 ] = 0x00;
	container_descriptor->name[ 6 ] = 0x00;
	container_descriptor->name[ 7 ] = 0x00;

	/* Test regular cases
	 */
	result = libfsclfs_container_descriptor_get_utf8_name_size(
	          container_descriptor,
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
	result = libfsclfs_container_descriptor_get_utf8_name_size(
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

	result = libfsclfs_container_descriptor_get_utf8_name_size(
	          container_descriptor,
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

	/* Clean up (also exercises freeing non-NULL name)
	 */
	result = libfsclfs_container_descriptor_free(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container_descriptor",
	 container_descriptor );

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
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_container_descriptor_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_get_utf8_name(
     void )
{
	uint8_t utf8_string[ 16 ];

	libcerror_error_t *error                               = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	int result                                             = 0;

	/* Initialize test
	 */
	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	container_descriptor->name = (uint8_t *) memory_allocate(
	                                          sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor->name",
	 container_descriptor->name );

	container_descriptor->name_size = 8;

	container_descriptor->name[ 0 ] = 0x78;
	container_descriptor->name[ 1 ] = 0x00;
	container_descriptor->name[ 2 ] = 0x79;
	container_descriptor->name[ 3 ] = 0x00;
	container_descriptor->name[ 4 ] = 0x7a;
	container_descriptor->name[ 5 ] = 0x00;
	container_descriptor->name[ 6 ] = 0x00;
	container_descriptor->name[ 7 ] = 0x00;

	/* Test regular cases
	 */
	result = libfsclfs_container_descriptor_get_utf8_name(
	          container_descriptor,
	          utf8_string,
	          16,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSCLFS_TEST_ASSERT_EQUAL_UINT8(
	 "utf8_string[ 0 ]",
	 utf8_string[ 0 ],
	 0x78 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT8(
	 "utf8_string[ 3 ]",
	 utf8_string[ 3 ],
	 0x00 );

	/* Test error cases
	 */
	result = libfsclfs_container_descriptor_get_utf8_name(
	          NULL,
	          utf8_string,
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

	result = libfsclfs_container_descriptor_get_utf8_name(
	          container_descriptor,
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

	result = libfsclfs_container_descriptor_get_utf8_name(
	          container_descriptor,
	          utf8_string,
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

	/* Clean up
	 */
	result = libfsclfs_container_descriptor_free(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container_descriptor",
	 container_descriptor );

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
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_container_descriptor_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_get_utf16_name_size(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	size_t utf16_string_size                               = 0;
	int result                                             = 0;

	/* Initialize test
	 */
	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	container_descriptor->name = (uint8_t *) memory_allocate(
	                                          sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor->name",
	 container_descriptor->name );

	container_descriptor->name_size = 8;

	container_descriptor->name[ 0 ] = 0x78;
	container_descriptor->name[ 1 ] = 0x00;
	container_descriptor->name[ 2 ] = 0x79;
	container_descriptor->name[ 3 ] = 0x00;
	container_descriptor->name[ 4 ] = 0x7a;
	container_descriptor->name[ 5 ] = 0x00;
	container_descriptor->name[ 6 ] = 0x00;
	container_descriptor->name[ 7 ] = 0x00;

	/* Test regular cases
	 */
	result = libfsclfs_container_descriptor_get_utf16_name_size(
	          container_descriptor,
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
	result = libfsclfs_container_descriptor_get_utf16_name_size(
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

	result = libfsclfs_container_descriptor_get_utf16_name_size(
	          container_descriptor,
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
	result = libfsclfs_container_descriptor_free(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container_descriptor",
	 container_descriptor );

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
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_container_descriptor_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_descriptor_get_utf16_name(
     void )
{
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error                               = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	int result                                             = 0;

	/* Initialize test
	 */
	result = libfsclfs_container_descriptor_initialize(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor",
	 container_descriptor );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	container_descriptor->name = (uint8_t *) memory_allocate(
	                                          sizeof( uint8_t ) * 8 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "container_descriptor->name",
	 container_descriptor->name );

	container_descriptor->name_size = 8;

	container_descriptor->name[ 0 ] = 0x78;
	container_descriptor->name[ 1 ] = 0x00;
	container_descriptor->name[ 2 ] = 0x79;
	container_descriptor->name[ 3 ] = 0x00;
	container_descriptor->name[ 4 ] = 0x7a;
	container_descriptor->name[ 5 ] = 0x00;
	container_descriptor->name[ 6 ] = 0x00;
	container_descriptor->name[ 7 ] = 0x00;

	/* Test regular cases
	 */
	result = libfsclfs_container_descriptor_get_utf16_name(
	          container_descriptor,
	          utf16_string,
	          16,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSCLFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 0 ]",
	 utf16_string[ 0 ],
	 0x0078 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_string[ 3 ]",
	 utf16_string[ 3 ],
	 0x0000 );

	/* Test error cases
	 */
	result = libfsclfs_container_descriptor_get_utf16_name(
	          NULL,
	          utf16_string,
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

	result = libfsclfs_container_descriptor_get_utf16_name(
	          container_descriptor,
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

	result = libfsclfs_container_descriptor_get_utf16_name(
	          container_descriptor,
	          utf16_string,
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

	/* Clean up
	 */
	result = libfsclfs_container_descriptor_free(
	          &container_descriptor,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container_descriptor",
	 container_descriptor );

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
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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
	 "libfsclfs_container_descriptor_initialize",
	 fsclfs_test_container_descriptor_initialize );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_descriptor_free",
	 fsclfs_test_container_descriptor_free );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_descriptor_read_data",
	 fsclfs_test_container_descriptor_read_data );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_descriptor_get_size",
	 fsclfs_test_container_descriptor_get_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_descriptor_get_utf8_name_size",
	 fsclfs_test_container_descriptor_get_utf8_name_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_descriptor_get_utf8_name",
	 fsclfs_test_container_descriptor_get_utf8_name );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_descriptor_get_utf16_name_size",
	 fsclfs_test_container_descriptor_get_utf16_name_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_descriptor_get_utf16_name",
	 fsclfs_test_container_descriptor_get_utf16_name );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

