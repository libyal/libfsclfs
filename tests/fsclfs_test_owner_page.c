/*
 * Library owner_page type test program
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

#include "fsclfs_test_libbfio.h"
#include "fsclfs_test_libcerror.h"
#include "fsclfs_test_libfsclfs.h"
#include "fsclfs_test_macros.h"
#include "fsclfs_test_memory.h"
#include "fsclfs_test_unused.h"

#include "../libfsclfs/libfsclfs_io_handle.h"
#include "../libfsclfs/libfsclfs_libcdata.h"
#include "../libfsclfs/libfsclfs_log_range.h"
#include "../libfsclfs/libfsclfs_owner_page.h"

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

/* Tests the libfsclfs_owner_page_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_owner_page_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libfsclfs_owner_page_t *owner_page = NULL;
	int result                         = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 3;
	int number_of_memset_fail_tests    = 1;
	int test_number                    = 0;
#endif

	/* Test regular cases
	 */
	result = libfsclfs_owner_page_initialize(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "owner_page",
	 owner_page );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_owner_page_free(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "owner_page",
	 owner_page );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_owner_page_initialize(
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

	owner_page = (libfsclfs_owner_page_t *) 0x12345678UL;

	result = libfsclfs_owner_page_initialize(
	          &owner_page,
	          &error );

	owner_page = NULL;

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
		/* Test libfsclfs_owner_page_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_owner_page_initialize(
		          &owner_page,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( owner_page != NULL )
			{
				libfsclfs_owner_page_free(
				 &owner_page,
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
			 "owner_page",
			 owner_page );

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
		/* Test libfsclfs_owner_page_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = libfsclfs_owner_page_initialize(
		          &owner_page,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( owner_page != NULL )
			{
				libfsclfs_owner_page_free(
				 &owner_page,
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
			 "owner_page",
			 owner_page );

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
	if( owner_page != NULL )
	{
		libfsclfs_owner_page_free(
		 &owner_page,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_owner_page_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_owner_page_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_owner_page_free(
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

/* Tests the libfsclfs_owner_page_read function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_owner_page_read(
     void )
{
	uint8_t block_data[ 512 ];
	uint8_t region_data[ 5120 ];

	libbfio_handle_t *file_io_handle   = NULL;
	libcerror_error_t *error           = NULL;
	libfsclfs_io_handle_t *io_handle   = NULL;
	libfsclfs_owner_page_t *owner_page = NULL;
	int result                         = 0;

	/* Initialize test
	 */
	result = libfsclfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->bytes_per_sector         = 512;
	io_handle->region_size              = 4608;
	io_handle->region_owner_page_offset = 4096;

	result = libfsclfs_owner_page_initialize(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "owner_page",
	 owner_page );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_set(
	     block_data,
	     0,
	     512 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     region_data,
	     0,
	     5120 ) == NULL )
	{
		goto on_error;
	}
	/* Construct a valid owner page block
	 */
	block_data[ 0 ]   = 0x15;
	block_data[ 1 ]   = 0x00;
	block_data[ 2 ]   = 0x01;
	block_data[ 3 ]   = 0x00;
	block_data[ 4 ]   = 0x01;
	block_data[ 6 ]   = 0x01;
	/* Sector mapping array offset: 0x00000070 (112)
	 */
	block_data[ 44 ]  = 0x70;
	/* Virtual log range array offset: 0x00000078 (120) -> 8 bytes of sector mapping (4 sectors)
	 */
	block_data[ 48 ]  = 0x78;
	/* Fix-up values offset: 0x000001f0 (496)
	 */
	block_data[ 104 ] = 0xf0;
	block_data[ 105 ] = 0x01;
	/* Sector mapping array: stream 1 sector 0, stream 1 sector 1, stream 1 sector 0 (new range), 0xff 0xff
	 */
	block_data[ 112 ] = 0x01;
	block_data[ 113 ] = 0x00;
	block_data[ 114 ] = 0x01;
	block_data[ 115 ] = 0x01;
	block_data[ 116 ] = 0x01;
	block_data[ 117 ] = 0x00;
	block_data[ 118 ] = 0xff;
	block_data[ 119 ] = 0xff;
	/* Virtual log range array for 2 streams (32 bytes at offset 120):
	 * stream 0: 0..0, stream 1: start_lsn = 0x0000000500000070, end_lsn = 0x0000000500001000
	 */
	block_data[ 136 ] = 0x70;
	block_data[ 140 ] = 0x05;
	block_data[ 145 ] = 0x10;
	block_data[ 148 ] = 0x05;
	/* Sector trailer
	 */
	block_data[ 510 ] = 0x60;
	block_data[ 511 ] = 0x01;

	if( memory_copy(
	     &( region_data[ 4096 ] ),
	     block_data,
	     112 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( region_data[ 4608 ] ),
	     &( block_data[ 112 ] ),
	     400 ) == NULL )
	{
		goto on_error;
	}
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          region_data,
	          5120,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsclfs_owner_page_read(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          2,
	          4096,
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
	result = libfsclfs_owner_page_read(
	          NULL,
	          io_handle,
	          file_io_handle,
	          2,
	          4096,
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

	result = libfsclfs_owner_page_read(
	          owner_page,
	          NULL,
	          file_io_handle,
	          2,
	          4096,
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

	result = libfsclfs_owner_page_read(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          0,
	          4096,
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

	/* Empty virtual_log_range_array_offset in block
	 */
	region_data[ 4096 + 44 ] = 0x00;
	region_data[ 4096 + 48 ] = 0x00;

	result = libfsclfs_owner_page_read(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          2,
	          4096,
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

	/* Empty sector_mapping_array_offset in block
	 */
	region_data[ 4096 + 48 ] = 0x78;

	result = libfsclfs_owner_page_read(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          2,
	          4096,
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
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_owner_page_free(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "owner_page",
	 owner_page );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_io_handle_free(
	          &io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( owner_page != NULL )
	{
		libfsclfs_owner_page_free(
		 &owner_page,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsclfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_owner_page_read_virtual_log_range_array function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_owner_page_read_virtual_log_range_array(
     void )
{
	uint8_t array_data[ 32 ];

	libcdata_array_t *virtual_log_ranges_array = NULL;
	libcerror_error_t *error                   = NULL;
	libfsclfs_owner_page_t *owner_page         = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfsclfs_owner_page_initialize(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &virtual_log_ranges_array,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     array_data,
	     0,
	     32 ) == NULL )
	{
		goto on_error;
	}
	array_data[ 16 ] = 0x70;
	array_data[ 20 ] = 0x05;
	array_data[ 25 ] = 0x10;
	array_data[ 28 ] = 0x05;

	/* Test regular cases
	 */
	result = libfsclfs_owner_page_read_virtual_log_range_array(
	          owner_page,
	          virtual_log_ranges_array,
	          2,
	          array_data,
	          32,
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
	result = libfsclfs_owner_page_read_virtual_log_range_array(
	          NULL,
	          virtual_log_ranges_array,
	          2,
	          array_data,
	          32,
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

	result = libfsclfs_owner_page_read_virtual_log_range_array(
	          owner_page,
	          virtual_log_ranges_array,
	          0,
	          array_data,
	          32,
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

	result = libfsclfs_owner_page_read_virtual_log_range_array(
	          owner_page,
	          virtual_log_ranges_array,
	          2,
	          NULL,
	          32,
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

	result = libfsclfs_owner_page_read_virtual_log_range_array(
	          owner_page,
	          virtual_log_ranges_array,
	          2,
	          array_data,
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

	result = libfsclfs_owner_page_read_virtual_log_range_array(
	          owner_page,
	          NULL,
	          2,
	          array_data,
	          32,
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
	result = libcdata_array_free(
	          &virtual_log_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsclfs_log_range_free,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_owner_page_free(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( virtual_log_ranges_array != NULL )
	{
		libcdata_array_free(
		 &virtual_log_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsclfs_log_range_free,
		 NULL );
	}
	if( owner_page != NULL )
	{
		libfsclfs_owner_page_free(
		 &owner_page,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_owner_page_read_sector_mapping_array function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_owner_page_read_sector_mapping_array(
     void )
{
	uint8_t bad_mapping_data[ 4 ]              = { 0x00, 0x00, 0x01, 0x00 };
	uint8_t mapping_data[ 8 ]                  = { 0x01, 0x00, 0x01, 0x01, 0x02, 0x00, 0xff, 0xff };
	uint8_t range_array_data[ 48 ];

	libcdata_array_t *virtual_log_ranges_array = NULL;
	libcerror_error_t *error                   = NULL;
	libfsclfs_io_handle_t *io_handle           = NULL;
	libfsclfs_owner_page_t *owner_page         = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfsclfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->bytes_per_sector         = 512;
	io_handle->region_size              = 8192;
	io_handle->region_owner_page_offset = 4096;

	result = libfsclfs_owner_page_initialize(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_initialize(
	          &virtual_log_ranges_array,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     range_array_data,
	     0,
	     48 ) == NULL )
	{
		goto on_error;
	}
	range_array_data[ 16 ] = 0x70;
	range_array_data[ 20 ] = 0x05;

	result = libfsclfs_owner_page_read_virtual_log_range_array(
	          owner_page,
	          virtual_log_ranges_array,
	          3,
	          range_array_data,
	          48,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsclfs_owner_page_read_sector_mapping_array(
	          owner_page,
	          io_handle,
	          virtual_log_ranges_array,
	          3,
	          4096,
	          mapping_data,
	          8,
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
	result = libfsclfs_owner_page_read_sector_mapping_array(
	          NULL,
	          io_handle,
	          virtual_log_ranges_array,
	          3,
	          4096,
	          mapping_data,
	          8,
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

	result = libfsclfs_owner_page_read_sector_mapping_array(
	          owner_page,
	          NULL,
	          virtual_log_ranges_array,
	          3,
	          4096,
	          mapping_data,
	          8,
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

	result = libfsclfs_owner_page_read_sector_mapping_array(
	          owner_page,
	          io_handle,
	          virtual_log_ranges_array,
	          3,
	          4096,
	          NULL,
	          8,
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

	result = libfsclfs_owner_page_read_sector_mapping_array(
	          owner_page,
	          io_handle,
	          virtual_log_ranges_array,
	          3,
	          4096,
	          mapping_data,
	          ( 1024 * 2 ) + 1,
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

	result = libfsclfs_owner_page_read_sector_mapping_array(
	          owner_page,
	          io_handle,
	          virtual_log_ranges_array,
	          0,
	          4096,
	          mapping_data,
	          8,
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

	result = libfsclfs_owner_page_read_sector_mapping_array(
	          owner_page,
	          io_handle,
	          virtual_log_ranges_array,
	          3,
	          4096,
	          bad_mapping_data,
	          4,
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
	result = libcdata_array_free(
	          &virtual_log_ranges_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfsclfs_log_range_free,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_owner_page_free(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_io_handle_free(
	          &io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( virtual_log_ranges_array != NULL )
	{
		libcdata_array_free(
		 &virtual_log_ranges_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfsclfs_log_range_free,
		 NULL );
	}
	if( owner_page != NULL )
	{
		libfsclfs_owner_page_free(
		 &owner_page,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsclfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_owner_page_read_scan_region function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_owner_page_read_scan_region(
     void )
{
	uint8_t region_data[ 1024 ];

	libbfio_handle_t *file_io_handle   = NULL;
	libcerror_error_t *error           = NULL;
	libfsclfs_io_handle_t *io_handle   = NULL;
	libfsclfs_owner_page_t *owner_page = NULL;
	uint32_t physical_block_offset     = 0;
	int result                         = 0;

	/* Initialize test
	 */
	result = libfsclfs_io_handle_initialize(
	          &io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->bytes_per_sector         = 512;
	io_handle->region_size              = 4096;
	io_handle->region_owner_page_offset = 1024;

	result = libfsclfs_owner_page_initialize(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     region_data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	/* Valid 512-byte block at offset 0 (second sector left zero to exercise skip)
	 */
	region_data[ 0 ]   = 0x15;
	region_data[ 1 ]   = 0x00;
	region_data[ 2 ]   = 0x01;
	region_data[ 3 ]   = 0x01;
	region_data[ 4 ]   = 0x01;
	region_data[ 6 ]   = 0x01;
	/* physical_lsn = 0x0000000500000000 (lower 32 bits match block_offset 0)
	 */
	region_data[ 28 ]  = 0x05;
	/* record_data_offset = 0x70 (112)
	 */
	region_data[ 40 ]  = 0x70;
	/* fixup_values_offset = 0x01f0 (496)
	 */
	region_data[ 104 ] = 0xf0;
	region_data[ 105 ] = 0x01;
	/* virtual_lsn at record_data_offset (112): container 5, offset 0x00000200
	 */
	region_data[ 113 ] = 0x02;
	region_data[ 116 ] = 0x05;
	/* Sector trailer
	 */
	region_data[ 510 ] = 0x60;
	region_data[ 511 ] = 0x01;

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          region_data,
	          1024,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libfsclfs_owner_page_read_scan_region(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          2,
	          1024,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Verify get_physical_block_offset on scanned owner page
	 */
	result = libfsclfs_owner_page_get_physical_block_offset(
	          owner_page,
	          5,
	          0x00000200,
	          &physical_block_offset,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "physical_block_offset",
	 physical_block_offset,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_owner_page_read_scan_region(
	          NULL,
	          io_handle,
	          file_io_handle,
	          2,
	          1024,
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

	result = libfsclfs_owner_page_read_scan_region(
	          owner_page,
	          NULL,
	          file_io_handle,
	          2,
	          1024,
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

	/* Invalid stream_number == 0
	 */
	region_data[ 3 ] = 0x00;

	result = libfsclfs_owner_page_read_scan_region(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          2,
	          1024,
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

	/* Mismatched physical_lsn != block_offset
	 */
	region_data[ 3 ]  = 0x01;
	region_data[ 25 ] = 0x02;

	result = libfsclfs_owner_page_read_scan_region(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          2,
	          1024,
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

	/* Empty record_data_offset
	 */
	region_data[ 25 ] = 0x00;
	region_data[ 40 ] = 0x00;

	result = libfsclfs_owner_page_read_scan_region(
	          owner_page,
	          io_handle,
	          file_io_handle,
	          2,
	          1024,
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
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_owner_page_free(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_io_handle_free(
	          &io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( owner_page != NULL )
	{
		libfsclfs_owner_page_free(
		 &owner_page,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libfsclfs_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_owner_page_get_physical_block_offset function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_owner_page_get_physical_block_offset(
     void )
{
	libcerror_error_t *error                  = NULL;
	libfsclfs_log_range_t *physical_log_range = NULL;
	libfsclfs_log_range_t *virtual_log_range  = NULL;
	libfsclfs_owner_page_t *owner_page        = NULL;
	uint32_t physical_block_offset            = 0;
	int entry_index                           = 0;
	int result                                = 0;

	/* Initialize test
	 */
	result = libfsclfs_owner_page_initialize(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_log_range_initialize(
	          &physical_log_range,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	physical_log_range->start_lsn = 0x0000000500000400ULL;

	result = libfsclfs_log_range_initialize(
	          &virtual_log_range,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	virtual_log_range->start_lsn = 0x0000000500000200ULL;

	result = libcdata_array_append_entry(
	          owner_page->physical_log_ranges_array,
	          &entry_index,
	          (intptr_t *) physical_log_range,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	physical_log_range = NULL;

	/* Test mismatched array counts error case
	 */
	result = libfsclfs_owner_page_get_physical_block_offset(
	          owner_page,
	          5,
	          0x00000200,
	          &physical_block_offset,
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

	result = libcdata_array_append_entry(
	          owner_page->virtual_log_ranges_array,
	          &entry_index,
	          (intptr_t *) virtual_log_range,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	virtual_log_range = NULL;

	/* Test regular cases (found and not found)
	 */
	result = libfsclfs_owner_page_get_physical_block_offset(
	          owner_page,
	          5,
	          0x00000200,
	          &physical_block_offset,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "physical_block_offset",
	 physical_block_offset,
	 0x00000400 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_owner_page_get_physical_block_offset(
	          owner_page,
	          5,
	          0x00000999,
	          &physical_block_offset,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_owner_page_get_physical_block_offset(
	          NULL,
	          5,
	          0x00000200,
	          &physical_block_offset,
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

	result = libfsclfs_owner_page_get_physical_block_offset(
	          owner_page,
	          5,
	          0x00000200,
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
	result = libfsclfs_owner_page_free(
	          &owner_page,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "owner_page",
	 owner_page );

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
	if( physical_log_range != NULL )
	{
		libfsclfs_log_range_free(
		 &physical_log_range,
		 NULL );
	}
	if( virtual_log_range != NULL )
	{
		libfsclfs_log_range_free(
		 &virtual_log_range,
		 NULL );
	}
	if( owner_page != NULL )
	{
		libfsclfs_owner_page_free(
		 &owner_page,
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
	 "libfsclfs_owner_page_initialize",
	 fsclfs_test_owner_page_initialize );

	FSCLFS_TEST_RUN(
	 "libfsclfs_owner_page_free",
	 fsclfs_test_owner_page_free );

	FSCLFS_TEST_RUN(
	 "libfsclfs_owner_page_read",
	 fsclfs_test_owner_page_read );

	FSCLFS_TEST_RUN(
	 "libfsclfs_owner_page_read_virtual_log_range_array",
	 fsclfs_test_owner_page_read_virtual_log_range_array );

	FSCLFS_TEST_RUN(
	 "libfsclfs_owner_page_read_sector_mapping_array",
	 fsclfs_test_owner_page_read_sector_mapping_array );

	FSCLFS_TEST_RUN(
	 "libfsclfs_owner_page_read_scan_region",
	 fsclfs_test_owner_page_read_scan_region );

	FSCLFS_TEST_RUN(
	 "libfsclfs_owner_page_get_physical_block_offset",
	 fsclfs_test_owner_page_get_physical_block_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

