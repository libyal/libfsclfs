/*
 * Library block type test program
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
#include <byte_stream.h>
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

#include "../libfsclfs/libfsclfs_block.h"
#include "../libfsclfs/libfsclfs_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

/* Tests the libfsclfs_block_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_block_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsclfs_block_t *block        = NULL;
	int result                      = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libfsclfs_block_initialize(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block",
	 block );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_block_free(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "block",
	 block );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_block_initialize(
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

	block = (libfsclfs_block_t *) 0x12345678UL;

	result = libfsclfs_block_initialize(
	          &block,
	          &error );

	block = NULL;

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
		/* Test libfsclfs_block_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_block_initialize(
		          &block,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( block != NULL )
			{
				libfsclfs_block_free(
				 &block,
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
			 "block",
			 block );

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
		/* Test libfsclfs_block_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = libfsclfs_block_initialize(
		          &block,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( block != NULL )
			{
				libfsclfs_block_free(
				 &block,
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
			 "block",
			 block );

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
	if( block != NULL )
	{
		libfsclfs_block_free(
		 &block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_block_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_block_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_block_free(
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

/* Initializes a valid 512-byte block buffer for testing
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_block_initialize_test_data(
     uint8_t *block_data,
     size_t block_data_size )
{
	if( memory_set(
	     block_data,
	     0,
	     block_data_size ) == NULL )
	{
		return( 0 );
	}
	/* Signature: 0x15 0x00
	 */
	block_data[ 0 ] = 0x15;
	block_data[ 1 ] = 0x00;

	/* Fixup place holder: 0x01, stream number: 1
	 */
	block_data[ 2 ] = 0x01;
	block_data[ 3 ] = 0x01;

	/* Number of sectors: 1, copy: 1
	 */
	block_data[ 4 ] = 0x01;
	block_data[ 6 ] = 0x01;

	/* Record data offset: 0x00000070 (112)
	 */
	block_data[ 40 ] = 0x70;

	/* Fix-up values offset: 0x000001f0 (496)
	 */
	block_data[ 104 ] = 0xf0;
	block_data[ 105 ] = 0x01;

	/* Fix-up replacement value at offset 496
	 */
	block_data[ 496 ] = 0xaa;
	block_data[ 497 ] = 0xbb;

	/* Sector trailer at offset 510: first (0x40) | last (0x20), place holder (0x01)
	 */
	block_data[ 510 ] = 0x60;
	block_data[ 511 ] = 0x01;

	return( 1 );
}

/* Tests the libfsclfs_block_read function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_block_read(
     void )
{
	uint8_t block_data[ 512 ];
	uint8_t region_data[ 8704 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfsclfs_block_t *block         = NULL;
	libfsclfs_io_handle_t *io_handle = NULL;
	int result                       = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 1;
	int number_of_realloc_fail_tests = 1;
	int test_number                  = 0;
#endif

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
	io_handle->region_size              = 8192;
	io_handle->region_owner_page_offset = 4096;

	result = libfsclfs_block_initialize(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block",
	 block );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          block_data,
	          512,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "block->size",
	 block->size,
	 512 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT8(
	 "block->data[ 510 ]",
	 block->data[ 510 ],
	 0xaa );

	FSCLFS_TEST_ASSERT_EQUAL_UINT8(
	 "block->data[ 511 ]",
	 block->data[ 511 ],
	 0xbb );

	/* Test reading again into a block that already has data
	 */
	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test region-spanning block read
	 */
	if( memory_set(
	     region_data,
	     0,
	     8704 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( region_data[ 3840 ] ),
	     block_data,
	     112 + 256 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( region_data[ 8192 ] ),
	     &( block_data[ 112 + 256 ] ),
	     512 - 112 - 256 ) == NULL )
	{
		goto on_error;
	}
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          region_data,
	          8704,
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

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
	          3840,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset block->data before error tests to avoid dangling pointer on failed read
	 */
	memory_free(
	 block->data );

	block->data = NULL;
	block->size = 0;

	/* Test error cases
	 */
	result = libfsclfs_block_read(
	          NULL,
	          io_handle,
	          file_io_handle,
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

	result = libfsclfs_block_read(
	          block,
	          NULL,
	          file_io_handle,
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

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          NULL,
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

	/* Test truncated block header
	 */
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          block_data,
	          16,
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

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Test truncated block body
	 */
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          block_data,
	          112,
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

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Switch back to full 512-byte buffer for header validation error cases
	 */
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          block_data,
	          512,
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

	/* Invalid signature
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 0 ] = 0xff;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Mismatched number_of_sectors and copy
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 6 ] = 0x02;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Zero number_of_sectors
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 4 ] = 0x00;
	block_data[ 6 ] = 0x00;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Invalid fixup_values_offset (< header size)
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 104 ] = 0x10;
	block_data[ 105 ] = 0x00;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Invalid record_data_offset (< header size)
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 40 ] = 0x10;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Invalid virtual_log_range_array_offset (< header size)
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 48 ] = 0x10;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Invalid sector_mapping_array_offset (< header size)
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 44 ] = 0x10;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Invalid fixup_values_offset (>= block_size - number_of_sectors * 2)
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 104 ] = 0xfe;
	block_data[ 105 ] = 0x01;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Fixup value >= 0x80
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 510 ] = 0x80;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Fixup value missing first-sector flag (0x40)
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 510 ] = 0x20;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Fixup value missing last-sector flag (0x20)
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 510 ] = 0x40;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Fixup value with invalid remaining bits
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 510 ] = 0x61;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

	/* Fixup place holder mismatch
	 */
	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );
	block_data[ 511 ] = 0x02;

	result = libfsclfs_block_read(
	          block,
	          io_handle,
	          file_io_handle,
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

#if defined( HAVE_FSCLFS_TEST_MEMORY )

	fsclfs_test_block_initialize_test_data(
	 block_data,
	 512 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsclfs_block_read with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_block_read(
		          block,
		          io_handle,
		          file_io_handle,
		          0,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSCLFS_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_realloc_fail_tests;
	     test_number++ )
	{
		/* Test libfsclfs_block_read with realloc failing
		 */
		fsclfs_test_realloc_attempts_before_fail = test_number;

		result = libfsclfs_block_read(
		          block,
		          io_handle,
		          file_io_handle,
		          0,
		          &error );

		if( fsclfs_test_realloc_attempts_before_fail != -1 )
		{
			fsclfs_test_realloc_attempts_before_fail = -1;
		}
		else
		{
			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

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
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_block_free(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "block",
	 block );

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
	if( block != NULL )
	{
		libfsclfs_block_free(
		 &block,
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

/* Tests the libfsclfs_block_get_record_data function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_block_get_record_data(
     void )
{
	libcerror_error_t *error = NULL;
	libfsclfs_block_t *block = NULL;
	uint8_t *data            = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libfsclfs_block_initialize(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block",
	 block );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block->data = (uint8_t *) memory_allocate(
	                           sizeof( uint8_t ) * 512 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block->data",
	 block->data );

	block->size                = 512;
	block->fixup_values_offset = 496;

	/* Test empty offset case
	 */
	result = libfsclfs_block_get_record_data(
	          block,
	          &data,
	          &data_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	block->record_data_offset = 112;

	result = libfsclfs_block_get_record_data(
	          block,
	          &data,
	          &data_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 384 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_block_get_record_data(
	          NULL,
	          &data,
	          &data_size,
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

	result = libfsclfs_block_get_record_data(
	          block,
	          NULL,
	          &data_size,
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

	result = libfsclfs_block_get_record_data(
	          block,
	          &data,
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
	result = libfsclfs_block_free(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "block",
	 block );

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
	if( block != NULL )
	{
		libfsclfs_block_free(
		 &block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_block_get_sector_mapping_array_data function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_block_get_sector_mapping_array_data(
     void )
{
	libcerror_error_t *error = NULL;
	libfsclfs_block_t *block = NULL;
	uint8_t *data            = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libfsclfs_block_initialize(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block",
	 block );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block->data = (uint8_t *) memory_allocate(
	                           sizeof( uint8_t ) * 512 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block->data",
	 block->data );

	block->size                           = 512;
	block->virtual_log_range_array_offset = 144;

	/* Test empty offset case
	 */
	result = libfsclfs_block_get_sector_mapping_array_data(
	          block,
	          &data,
	          &data_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	block->sector_mapping_array_offset = 112;

	result = libfsclfs_block_get_sector_mapping_array_data(
	          block,
	          &data,
	          &data_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 32 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_block_get_sector_mapping_array_data(
	          NULL,
	          &data,
	          &data_size,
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

	result = libfsclfs_block_get_sector_mapping_array_data(
	          block,
	          NULL,
	          &data_size,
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

	result = libfsclfs_block_get_sector_mapping_array_data(
	          block,
	          &data,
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
	result = libfsclfs_block_free(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "block",
	 block );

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
	if( block != NULL )
	{
		libfsclfs_block_free(
		 &block,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_block_get_virtual_log_range_array_data function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_block_get_virtual_log_range_array_data(
     void )
{
	libcerror_error_t *error = NULL;
	libfsclfs_block_t *block = NULL;
	uint8_t *data            = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libfsclfs_block_initialize(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block",
	 block );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	block->data = (uint8_t *) memory_allocate(
	                           sizeof( uint8_t ) * 512 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "block->data",
	 block->data );

	block->size                = 512;
	block->fixup_values_offset = 496;

	/* Test empty offset case
	 */
	result = libfsclfs_block_get_virtual_log_range_array_data(
	          block,
	          &data,
	          &data_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	block->virtual_log_range_array_offset = 144;

	result = libfsclfs_block_get_virtual_log_range_array_data(
	          block,
	          &data,
	          &data_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 352 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_block_get_virtual_log_range_array_data(
	          NULL,
	          &data,
	          &data_size,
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

	result = libfsclfs_block_get_virtual_log_range_array_data(
	          block,
	          NULL,
	          &data_size,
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

	result = libfsclfs_block_get_virtual_log_range_array_data(
	          block,
	          &data,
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
	result = libfsclfs_block_free(
	          &block,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "block",
	 block );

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
	if( block != NULL )
	{
		libfsclfs_block_free(
		 &block,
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
	 "libfsclfs_block_initialize",
	 fsclfs_test_block_initialize );

	FSCLFS_TEST_RUN(
	 "libfsclfs_block_free",
	 fsclfs_test_block_free );

	FSCLFS_TEST_RUN(
	 "libfsclfs_block_read",
	 fsclfs_test_block_read );

	FSCLFS_TEST_RUN(
	 "libfsclfs_block_get_record_data",
	 fsclfs_test_block_get_record_data );

	FSCLFS_TEST_RUN(
	 "libfsclfs_block_get_sector_mapping_array_data",
	 fsclfs_test_block_get_sector_mapping_array_data );

	FSCLFS_TEST_RUN(
	 "libfsclfs_block_get_virtual_log_range_array_data",
	 fsclfs_test_block_get_virtual_log_range_array_data );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

