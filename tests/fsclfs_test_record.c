/*
 * Library record type test program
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

#include "../libfsclfs/libfsclfs_record.h"

/* Tests the libfsclfs_record_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_record_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_record_free(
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

/* Tests the libfsclfs_record_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_record_initialize(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_record_t *record                       = NULL;
	libfsclfs_record_value_t *record_value           = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	int result                                       = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int number_of_memset_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Initialize test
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

	result = libfsclfs_record_value_initialize(
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value",
	 record_value );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_record_free(
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value = NULL;

	/* Test error cases
	 */
	result = libfsclfs_record_initialize(
	          NULL,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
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

	record = (libfsclfs_record_t *) 0x12345678UL;

	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0,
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

	result = libfsclfs_record_initialize(
	          &record,
	          NULL,
	          record_value,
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

	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0xff,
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
		/* Test libfsclfs_record_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_record_initialize(
		          &record,
		          (libfsclfs_internal_stream_t *) stream,
		          record_value,
		          0,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( record != NULL )
			{
				libfsclfs_record_free(
				 &record,
				 NULL );

				record_value = NULL;
			}
		}
		else
		{
			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "record",
			 record );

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
		/* Test libfsclfs_record_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = libfsclfs_record_initialize(
		          &record,
		          (libfsclfs_internal_stream_t *) stream,
		          record_value,
		          0,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( record != NULL )
			{
				libfsclfs_record_free(
				 &record,
				 NULL );

				record_value = NULL;
			}
		}
		else
		{
			FSCLFS_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			FSCLFS_TEST_ASSERT_IS_NULL(
			 "record",
			 record );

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

		record_value = NULL;
	}
	if( record_value != NULL )
	{
		libfsclfs_record_value_free(
		 &record_value,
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

/* Tests the libfsclfs_record_get_type function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_record_get_type(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_record_t *record                       = NULL;
	libfsclfs_record_value_t *record_value           = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint32_t record_type                             = 0;
	int result                                       = 0;

	/* Initialize test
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

	result = libfsclfs_record_value_initialize(
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value",
	 record_value );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value->type = 28;

	result = libfsclfs_record_get_type(
	          record,
	          &record_type,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "record_type",
	 record_type,
	 28 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_record_get_type(
	          record,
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

	result = libfsclfs_record_get_type(
	          NULL,
	          &record_type,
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

	result = libfsclfs_record_free(
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value = NULL;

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

		record_value = NULL;
	}
	if( record_value != NULL )
	{
		libfsclfs_record_value_free(
		 &record_value,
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

/* Tests the libfsclfs_record_get_flags function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_record_get_flags(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_record_t *record                       = NULL;
	libfsclfs_record_value_t *record_value           = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint16_t record_flags                            = 0;
	int result                                       = 0;

	/* Initialize test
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

	result = libfsclfs_record_value_initialize(
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value",
	 record_value );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value->flags = 1;

	result = libfsclfs_record_get_flags(
	          record,
	          &record_flags,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT16(
	 "record_flags",
	 record_flags,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_record_get_flags(
	          record,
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

	result = libfsclfs_record_get_flags(
	          NULL,
	          &record_flags,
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

	result = libfsclfs_record_free(
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value = NULL;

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

		record_value = NULL;
	}
	if( record_value != NULL )
	{
		libfsclfs_record_value_free(
		 &record_value,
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

/* Tests the libfsclfs_record_get_previous_lsn function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_record_get_previous_lsn(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_record_t *record                       = NULL;
	libfsclfs_record_value_t *record_value           = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint64_t previous_lsn                            = 0;
	int result                                       = 0;

	/* Initialize test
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

	result = libfsclfs_record_value_initialize(
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value",
	 record_value );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value->previous_lsn = 0x1122334455667788ULL;

	result = libfsclfs_record_get_previous_lsn(
	          record,
	          &previous_lsn,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT64(
	 "previous_lsn",
	 previous_lsn,
	 (uint64_t) 0x1122334455667788 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_record_get_previous_lsn(
	          record,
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

	result = libfsclfs_record_get_previous_lsn(
	          NULL,
	          &previous_lsn,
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

	result = libfsclfs_record_free(
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value = NULL;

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

		record_value = NULL;
	}
	if( record_value != NULL )
	{
		libfsclfs_record_value_free(
		 &record_value,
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

/* Tests the libfsclfs_record_get_undo_next_lsn function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_record_get_undo_next_lsn(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_record_t *record                       = NULL;
	libfsclfs_record_value_t *record_value           = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint64_t undo_next_lsn                           = 0;
	int result                                       = 0;

	/* Initialize test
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

	result = libfsclfs_record_value_initialize(
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value",
	 record_value );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value->undo_next_lsn = 0x8877665544332211ULL;

	result = libfsclfs_record_get_undo_next_lsn(
	          record,
	          &undo_next_lsn,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT64(
	 "undo_next_lsn",
	 undo_next_lsn,
	 (uint64_t) 0x8877665544332211 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_record_get_undo_next_lsn(
	          record,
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

	result = libfsclfs_record_get_undo_next_lsn(
	          NULL,
	          &undo_next_lsn,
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

	result = libfsclfs_record_free(
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value = NULL;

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

		record_value = NULL;
	}
	if( record_value != NULL )
	{
		libfsclfs_record_value_free(
		 &record_value,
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

/* Tests the libfsclfs_record_get_data function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_record_get_data(
     void )
{
	libcerror_error_t *error                         = NULL;
	libfsclfs_record_t *record                       = NULL;
	libfsclfs_record_value_t *record_value           = NULL;
	libfsclfs_stream_t *stream                       = NULL;
	libfsclfs_stream_descriptor_t *stream_descriptor = NULL;
	libfsclfs_store_t *store                         = NULL;
	uint8_t *data                                    = NULL;
	size_t data_size                                 = 0;
	int result                                       = 0;

	/* Initialize test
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

	result = libfsclfs_record_value_initialize(
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value",
	 record_value );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libfsclfs_record_initialize(
	          &record,
	          (libfsclfs_internal_stream_t *) stream,
	          record_value,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value->data = (uint8_t *) memory_allocate(
	                                  sizeof( uint8_t ) * 13 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value->data",
	 record_value->data );

	if( memory_set(
	     record_value->data,
	     0,
	     sizeof( uint8_t ) * 13 ) == NULL )
	{
		goto on_error;
	}
	record_value->data_size = 13;

	result = libfsclfs_record_get_data(
	          record,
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
	 (size_t) 13 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_record_get_data(
	          record,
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

	result = libfsclfs_record_get_data(
	          record,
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

	result = libfsclfs_record_get_data(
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

	result = libfsclfs_record_free(
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record",
	 record );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_value = NULL;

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

		record_value = NULL;
	}
	if( record_value != NULL )
	{
		libfsclfs_record_value_free(
		 &record_value,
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
	 "libfsclfs_record_initialize",
	 fsclfs_test_record_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	FSCLFS_TEST_RUN(
	 "libfsclfs_record_free",
	 fsclfs_test_record_free );

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

	FSCLFS_TEST_RUN(
	 "libfsclfs_record_get_type",
	 fsclfs_test_record_get_type );

	FSCLFS_TEST_RUN(
	 "libfsclfs_record_get_flags",
	 fsclfs_test_record_get_flags );

	FSCLFS_TEST_RUN(
	 "libfsclfs_record_get_previous_lsn",
	 fsclfs_test_record_get_previous_lsn );

	FSCLFS_TEST_RUN(
	 "libfsclfs_record_get_undo_next_lsn",
	 fsclfs_test_record_get_undo_next_lsn );

	FSCLFS_TEST_RUN(
	 "libfsclfs_record_get_data",
	 fsclfs_test_record_get_data );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

