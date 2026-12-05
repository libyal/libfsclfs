/*
 * Library container type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsclfs_test_libcerror.h"
#include "fsclfs_test_libclocale.h"
#include "fsclfs_test_libfsclfs.h"
#include "fsclfs_test_libuna.h"
#include "fsclfs_test_macros.h"
#include "fsclfs_test_memory.h"
#include "fsclfs_test_unused.h"

#include "../libfsclfs/libfsclfs_container.h"
#include "../libfsclfs/libfsclfs_container_descriptor.h"
#include "../libfsclfs/libfsclfs_store.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsclfs_test_container generate verbose output
#define FSCLFS_TEST_CONTAINER_VERBOSE
 */

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int fsclfs_test_container_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "fsclfs_test_container_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int fsclfs_test_container_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "fsclfs_test_container_get_wide_source";
	size_t source_length    = 0;
	size_t wide_source_size = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsclfs_container_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_container_free(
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

/* Tests the libfsclfs_container_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_initialize(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_store_t *store                               = NULL;
	int result                                             = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests                        = 1;
	int number_of_memset_fail_tests                        = 1;
	int test_number                                        = 0;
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
	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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

	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libfsclfs_container_initialize(
	          NULL,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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

	container = (libfsclfs_container_t *) 0x12345678UL;

	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
	          &error );

	container = NULL;

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsclfs_container_initialize(
	          &container,
	          NULL,
	          container_descriptor,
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

	result = libfsclfs_container_initialize(
	          &container,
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
		/* Test libfsclfs_container_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_container_initialize(
		          &container,
		          (libfsclfs_internal_store_t *) store,
		          container_descriptor,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( container != NULL )
			{
				libfsclfs_container_free(
				 &container,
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
			 "container",
			 container );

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
		/* Test libfsclfs_container_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = libfsclfs_container_initialize(
		          &container,
		          (libfsclfs_internal_store_t *) store,
		          container_descriptor,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( container != NULL )
			{
				libfsclfs_container_free(
				 &container,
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
			 "container",
			 container );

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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

/* Tests the libfsclfs_container_open error cases
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_open_error(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_store_t *store                               = NULL;
	int result                                             = 0;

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

	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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

	/* Test error cases
	 */
	result = libfsclfs_container_open(
	          NULL,
	          "nonexistent_container",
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

	( (libfsclfs_internal_container_t *) container )->container_descriptor = NULL;

	result = libfsclfs_container_open(
	          container,
	          "nonexistent_container",
	          &error );

	( (libfsclfs_internal_container_t *) container )->container_descriptor = container_descriptor;

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsclfs_container_open(
	          container,
	          "nonexistent_container",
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libfsclfs_container_open_wide(
	          NULL,
	          L"nonexistent_container",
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

	( (libfsclfs_internal_container_t *) container )->container_descriptor = NULL;

	result = libfsclfs_container_open_wide(
	          container,
	          L"nonexistent_container",
	          &error );

	( (libfsclfs_internal_container_t *) container )->container_descriptor = container_descriptor;

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libfsclfs_container_open_wide(
	          container,
	          L"nonexistent_container",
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Clean up
	 */
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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

/* Tests the libfsclfs_container_get_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_get_size(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_store_t *store                               = NULL;
	size64_t size                                          = 0;
	int result                                             = 0;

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

	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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

	/* Test regular cases
	 */
	result = libfsclfs_container_get_size(
	          container,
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
	result = libfsclfs_container_get_size(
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

	result = libfsclfs_container_get_size(
	          container,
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
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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

/* Tests the libfsclfs_container_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_get_utf8_name_size(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_store_t *store                               = NULL;
	size_t utf8_string_size                                = 0;
	int result                                             = 0;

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

	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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
	result = libfsclfs_container_get_utf8_name_size(
	          container,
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
	result = libfsclfs_container_get_utf8_name_size(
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

	result = libfsclfs_container_get_utf8_name_size(
	          container,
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
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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

/* Tests the libfsclfs_container_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_get_utf8_name(
     void )
{
	uint8_t utf8_string[ 16 ];

	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_store_t *store                               = NULL;
	int result                                             = 0;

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

	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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
	result = libfsclfs_container_get_utf8_name(
	          container,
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

	/* Test error cases
	 */
	result = libfsclfs_container_get_utf8_name(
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

	result = libfsclfs_container_get_utf8_name(
	          container,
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

	/* Clean up
	 */
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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

/* Tests the libfsclfs_container_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_get_utf16_name_size(
     void )
{
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_store_t *store                               = NULL;
	size_t utf16_string_size                               = 0;
	int result                                             = 0;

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

	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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
	result = libfsclfs_container_get_utf16_name_size(
	          container,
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
	result = libfsclfs_container_get_utf16_name_size(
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

	result = libfsclfs_container_get_utf16_name_size(
	          container,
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
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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

/* Tests the libfsclfs_container_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_get_utf16_name(
     void )
{
	uint16_t utf16_string[ 16 ];

	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_store_t *store                               = NULL;
	int result                                             = 0;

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

	result = libfsclfs_container_initialize(
	          &container,
	          (libfsclfs_internal_store_t *) store,
	          container_descriptor,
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
	result = libfsclfs_container_get_utf16_name(
	          container,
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

	/* Test error cases
	 */
	result = libfsclfs_container_get_utf16_name(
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

	result = libfsclfs_container_get_utf16_name(
	          container,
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

	/* Clean up
	 */
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_descriptor != NULL )
	{
		libfsclfs_container_descriptor_free(
		 &container_descriptor,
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

/* Tests the libfsclfs_container_open function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_internal_store_t *internal_store             = NULL;
	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	int result                                             = 0;

	/* Initialize test
	 */
	result = fsclfs_test_container_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_container_initialize(
	          &container,
	          internal_store,
	          container_descriptor,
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

	/* Test open
	 */
	result = libfsclfs_container_open(
	          container,
	          narrow_source,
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
	result = libfsclfs_container_open(
	          container,
	          narrow_source,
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
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsclfs_container_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_container_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error                               = NULL;
	libfsclfs_container_t *container                       = NULL;
	libfsclfs_container_descriptor_t *container_descriptor = NULL;
	libfsclfs_internal_store_t *internal_store             = NULL;
	int result                                             = 0;

	/* Initialize test
	 */
	result = fsclfs_test_container_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_container_initialize(
	          &container,
	          internal_store,
	          container_descriptor,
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

	/* Test open
	 */
	result = libfsclfs_container_open_wide(
	          container,
	          wide_source,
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
	result = libfsclfs_container_open_wide(
	          container,
	          wide_source,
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
	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "container",
	 container );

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
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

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
	 "libfsclfs_container_initialize",
	 fsclfs_test_container_initialize );

#endif

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_free",
	 fsclfs_test_container_free );

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_open",
	 fsclfs_test_container_open_error );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_get_size",
	 fsclfs_test_container_get_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_get_utf8_name_size",
	 fsclfs_test_container_get_utf8_name_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_get_utf8_name",
	 fsclfs_test_container_get_utf8_name );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_get_utf16_name_size",
	 fsclfs_test_container_get_utf16_name_size );

	FSCLFS_TEST_RUN(
	 "libfsclfs_container_get_utf16_name",
	 fsclfs_test_container_get_utf16_name );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

