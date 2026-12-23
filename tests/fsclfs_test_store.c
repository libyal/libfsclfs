/*
 * Library store type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsclfs_test_getopt.h"
#include "fsclfs_test_libbfio.h"
#include "fsclfs_test_libcerror.h"
#include "fsclfs_test_libclocale.h"
#include "fsclfs_test_libfsclfs.h"
#include "fsclfs_test_libuna.h"
#include "fsclfs_test_macros.h"
#include "fsclfs_test_memory.h"

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )
#include "../libfsclfs/libfsclfs_container.h"
#include "../libfsclfs/libfsclfs_container_descriptor.h"
#include "../libfsclfs/libfsclfs_definitions.h"
#include "../libfsclfs/libfsclfs_libcdata.h"
#include "../libfsclfs/libfsclfs_owner_page.h"
#include "../libfsclfs/libfsclfs_record_value.h"
#include "../libfsclfs/libfsclfs_store.h"
#include "../libfsclfs/libfsclfs_stream.h"
#include "../libfsclfs/libfsclfs_stream_descriptor.h"
#endif

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make fsclfs_test_store generate verbose output
#define FSCLFS_TEST_STORE_VERBOSE
 */

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int fsclfs_test_store_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "fsclfs_test_store_get_narrow_source";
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
int fsclfs_test_store_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "fsclfs_test_store_get_wide_source";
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

/* Creates and opens a source store
 * Returns 1 if successful or -1 on error
 */
int fsclfs_test_store_open_source(
     libfsclfs_store_t **store,
     const system_character_t *source,
     libcerror_error_t **error )
{
	static char *function = "fsclfs_test_store_open_source";
	int result            = 0;

	if( store == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid store.",
		 function );

		return( -1 );
	}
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
	if( libfsclfs_store_initialize(
	     store,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize store.",
		 function );

		goto on_error;
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsclfs_store_open_wide(
	          *store,
	          source,
	          LIBFSCLFS_OPEN_READ,
	          error );
#else
	result = libfsclfs_store_open(
	          *store,
	          source,
	          LIBFSCLFS_OPEN_READ,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open store.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *store != NULL )
	{
		libfsclfs_store_free(
		 store,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source store
 * Returns 1 if successful or -1 on error
 */
int fsclfs_test_store_close_source(
     libfsclfs_store_t **store,
     libcerror_error_t **error )
{
	static char *function = "fsclfs_test_store_close_source";
	int result            = 0;

	if( store == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid store.",
		 function );

		return( -1 );
	}
	if( libfsclfs_store_close(
	     *store,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close store.",
		 function );

		result = -1;
	}
	if( libfsclfs_store_free(
	     store,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free store.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libfsclfs_store_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libfsclfs_store_t *store        = NULL;
	int result                      = 0;

#if defined( HAVE_FSCLFS_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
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

	/* Test error cases
	 */
	result = libfsclfs_store_initialize(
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

	store = (libfsclfs_store_t *) 0x12345678UL;

	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	store = NULL;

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
		/* Test libfsclfs_store_initialize with malloc failing
		 */
		fsclfs_test_malloc_attempts_before_fail = test_number;

		result = libfsclfs_store_initialize(
		          &store,
		          &error );

		if( fsclfs_test_malloc_attempts_before_fail != -1 )
		{
			fsclfs_test_malloc_attempts_before_fail = -1;

			if( store != NULL )
			{
				libfsclfs_store_free(
				 &store,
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
			 "store",
			 store );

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
		/* Test libfsclfs_store_initialize with memset failing
		 */
		fsclfs_test_memset_attempts_before_fail = test_number;

		result = libfsclfs_store_initialize(
		          &store,
		          &error );

		if( fsclfs_test_memset_attempts_before_fail != -1 )
		{
			fsclfs_test_memset_attempts_before_fail = -1;

			if( store != NULL )
			{
				libfsclfs_store_free(
				 &store,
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
			 "store",
			 store );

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
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_store_free function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_store_free(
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

/* Tests the libfsclfs_store_open function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libfsclfs_store_t *store = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = fsclfs_test_store_get_narrow_source(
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

	/* Test open
	 */
	result = libfsclfs_store_open(
	          store,
	          narrow_source,
	          LIBFSCLFS_OPEN_READ,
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
	result = libfsclfs_store_open(
	          store,
	          narrow_source,
	          LIBFSCLFS_OPEN_READ,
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
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libfsclfs_store_open_wide function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libfsclfs_store_t *store = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = fsclfs_test_store_get_wide_source(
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

	/* Test open
	 */
	result = libfsclfs_store_open_wide(
	          store,
	          wide_source,
	          LIBFSCLFS_OPEN_READ,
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
	result = libfsclfs_store_open_wide(
	          store,
	          wide_source,
	          LIBFSCLFS_OPEN_READ,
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
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libfsclfs_store_close function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libfsclfs_store_close(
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

/* Tests the libfsclfs_store_open and libfsclfs_store_close functions
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libfsclfs_store_t *store = NULL;
	int result               = 0;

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

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsclfs_store_open_wide(
	          store,
	          source,
	          LIBFSCLFS_OPEN_READ,
	          &error );
#else
	result = libfsclfs_store_open(
	          store,
	          source,
	          LIBFSCLFS_OPEN_READ,
	          &error );
#endif

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_close(
	          store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libfsclfs_store_open_wide(
	          store,
	          source,
	          LIBFSCLFS_OPEN_READ,
	          &error );
#else
	result = libfsclfs_store_open(
	          store,
	          source,
	          LIBFSCLFS_OPEN_READ,
	          &error );
#endif

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_close(
	          store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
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
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_store_get_number_of_containers function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_get_number_of_containers(
     libfsclfs_store_t *store )
{
	libcerror_error_t *error        = NULL;
	int number_of_containers        = 0;
	int number_of_containers_is_set = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_get_number_of_containers(
	          store,
	          &number_of_containers,
	          &error );

	FSCLFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_containers_is_set = result;

	/* Test error cases
	 */
	result = libfsclfs_store_get_number_of_containers(
	          NULL,
	          &number_of_containers,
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

	if( number_of_containers_is_set != 0 )
	{
		result = libfsclfs_store_get_number_of_containers(
		          store,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsclfs_store_get_number_of_streams function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_get_number_of_streams(
     libfsclfs_store_t *store )
{
	libcerror_error_t *error     = NULL;
	int number_of_streams        = 0;
	int number_of_streams_is_set = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libfsclfs_store_get_number_of_streams(
	          store,
	          &number_of_streams,
	          &error );

	FSCLFS_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	number_of_streams_is_set = result;

	/* Test error cases
	 */
	result = libfsclfs_store_get_number_of_streams(
	          NULL,
	          &number_of_streams,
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

	if( number_of_streams_is_set != 0 )
	{
		result = libfsclfs_store_get_number_of_streams(
		          store,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libfsclfs_store_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_signal_abort(
     void )
{
	libcerror_error_t *error = NULL;
	libfsclfs_store_t *store = NULL;
	int result               = 0;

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

	/* Test regular cases
	 */
	result = libfsclfs_store_signal_abort(
	          store,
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
	result = libfsclfs_store_signal_abort(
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
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

/* Applies sector fixups to a synthetic CLFS block buffer
 */
void fsclfs_test_store_apply_sector_fixups(
      uint8_t *block_data,
      uint16_t number_of_sectors,
      uint32_t fixup_values_offset )
{
	uint32_t fixup_offset       = 510;
	uint32_t fixup_value_offset = fixup_values_offset;
	uint16_t sector_index       = 0;
	uint8_t fixup_flags         = 0;

	for( sector_index = 0;
	     sector_index < number_of_sectors;
	     sector_index++ )
	{
		block_data[ fixup_value_offset ]     = block_data[ fixup_offset ];
		block_data[ fixup_value_offset + 1 ] = block_data[ fixup_offset + 1 ];

		fixup_flags = 0x00;

		if( sector_index == 0 )
		{
			fixup_flags |= 0x40;
		}
		if( ( sector_index + 1 ) == number_of_sectors )
		{
			fixup_flags |= 0x20;
		}
		block_data[ fixup_offset ]     = fixup_flags;
		block_data[ fixup_offset + 1 ] = 0x01;

		fixup_offset       += 512;
		fixup_value_offset += 2;
	}
}

/* Builds a synthetic 32256-byte CLFS base log (.blf) image in memory
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_build_synthetic_base_log(
     uint8_t *blf_data,
     size_t blf_data_size )
{
	uint8_t *block_data    = NULL;
	uint8_t *record_data   = NULL;
	uint32_t desc_index    = 0;
	uint32_t rec_offset    = 0;

	if( ( blf_data == NULL )
	 || ( blf_data_size < 32256 ) )
	{
		return( 0 );
	}
	if( memory_set(
	     blf_data,
	     0,
	     blf_data_size ) == NULL )
	{
		return( 0 );
	}
	/* Block 0: Block descriptors block (offset 0, 2 sectors = 1024 bytes)
	 */
	block_data = blf_data;

	block_data[ 0 ]   = 0x15;
	block_data[ 1 ]   = 0x00;
	block_data[ 2 ]   = 0x01;
	block_data[ 3 ]   = 0x00;
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 4 ] ),
	 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 6 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 40 ] ),
	 112 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 104 ] ),
	 1008 );

	/* Block descriptors header at offset 112 (76 bytes)
	 */
	record_data = &( block_data[ 112 ] );

	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 ] ),
	 0x00005f1cUL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 12 ] ),
	 0xc1f5c1f5UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 72 ] ),
	 6 );

	/* 6 block descriptors starting at offset 112 + 76 = 188 (24 bytes each)
	 */
	record_data = &( block_data[ 188 ] );

	for( desc_index = 0;
	     desc_index < 6;
	     desc_index++ )
	{
		if( desc_index == 0 )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( record_data[ 12 ] ),
			 1024 );
			byte_stream_copy_from_uint32_little_endian(
			 &( record_data[ 16 ] ),
			 0 );
		}
		else if( ( desc_index == 1 )
		      || ( desc_index == 2 ) )
		{
			/* Both descriptors point to the metadata block at offset 1024 (size 61 * 512 = 31232)
			 * The second one exercises the duplicate dump_count branch
			 */
			byte_stream_copy_from_uint32_little_endian(
			 &( record_data[ 12 ] ),
			 31232 );
			byte_stream_copy_from_uint32_little_endian(
			 &( record_data[ 16 ] ),
			 1024 );
		}
		else
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( record_data[ 12 ] ),
			 512 );
			byte_stream_copy_from_uint32_little_endian(
			 &( record_data[ 16 ] ),
			 0 );
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( record_data[ 20 ] ),
		 desc_index );

		record_data += 24;
	}
	fsclfs_test_store_apply_sector_fixups(
	 block_data,
	 2,
	 1008 );

	/* Block 1: Store metadata block (offset 1024, 61 sectors = 31232 bytes)
	 */
	block_data = &( blf_data[ 1024 ] );

	block_data[ 0 ]   = 0x15;
	block_data[ 1 ]   = 0x00;
	block_data[ 2 ]   = 0x01;
	block_data[ 3 ]   = 0x00;
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 4 ] ),
	 61 );
	byte_stream_copy_from_uint16_little_endian(
	 &( block_data[ 6 ] ),
	 61 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 40 ] ),
	 112 );
	byte_stream_copy_from_uint32_little_endian(
	 &( block_data[ 104 ] ),
	 30976 );

	/* Store metadata header at offset 112 (4920 bytes)
	 */
	record_data = &( block_data[ 112 ] );

	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4904 ] ),
	 528 );

	/* Information records start at offset 112 + 4920 (record_data_offset = 4920)
	 */
	rec_offset  = 4920;
	record_data = &( block_data[ 112 + 4920 ] );

	/* 1. File info record (0xc1fdf006, 48 bytes) for stream 0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 0xc1fdf006UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 24 ] ),
	 rec_offset + 48 + 136 );
	record_data += 48;
	rec_offset  += 48;

	/* 2. Stream 0 attributes record (0xc1fdf007, 136 bytes) + UTF-16LE name "s0\0" (6 bytes + 2 pad = 8 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 0xc1fdf007UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4 ] ),
	 136 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record_data[ 8 ] ),
	 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( record_data[ 8 + 56 ] ),
	 (uint64_t) 0x0000000500000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( record_data[ 8 + 72 ] ),
	 (uint64_t) 0x0000000500000000ULL );
	record_data += 136;
	rec_offset  += 136;

	record_data[ 0 ] = 's';
	record_data[ 2 ] = '0';
	record_data += 8;
	rec_offset  += 8;

	/* 3. Stream 1 attributes record (0xc1fdf007, 136 bytes, no name)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 0xc1fdf007UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4 ] ),
	 136 );
	byte_stream_copy_from_uint16_little_endian(
	 &( record_data[ 8 ] ),
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( record_data[ 8 + 56 ] ),
	 (uint64_t) 0x0000000500000000ULL );
	byte_stream_copy_from_uint64_little_endian(
	 &( record_data[ 8 + 72 ] ),
	 (uint64_t) 0x0000000500000000ULL );
	record_data += 136;
	rec_offset  += 136;

	/* 4. File info record (0xc1fdf006, 48 bytes) for container 0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 0xc1fdf006UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 24 ] ),
	 rec_offset + 48 + 48 );
	record_data += 48;
	rec_offset  += 48;

	/* 5. Container 0 attributes record (0xc1fdf008, 48 bytes): physical 0, logical 5, unknown2 = 1 + name "c0\0" (8 bytes)
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 0xc1fdf008UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 ] ),
	 512 * 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 8 ] ),
	 0 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 12 ] ),
	 5 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 16 ] ),
	 1 );
	record_data += 48;
	rec_offset  += 48;

	record_data[ 0 ] = 'c';
	record_data[ 2 ] = '0';
	record_data += 8;
	rec_offset  += 8;

	/* 6. Container 1 attributes record (0xc1fdf008, 48 bytes): physical 1, logical 3, unknown2 = 1
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 0xc1fdf008UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 ] ),
	 512 * 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 8 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 12 ] ),
	 3 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 16 ] ),
	 1 );
	record_data += 48;
	rec_offset  += 48;

	/* 7. Container 2 attributes record (0xc1fdf008, 48 bytes): physical 2, logical 7, unknown2 = 1
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 0 ] ),
	 0xc1fdf008UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 4 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 ] ),
	 512 * 1024 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 8 ] ),
	 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 12 ] ),
	 7 );
	byte_stream_copy_from_uint32_little_endian(
	 &( record_data[ 8 + 16 ] ),
	 1 );

	fsclfs_test_store_apply_sector_fixups(
	 block_data,
	 61,
	 30976 );

	return( 1 );
}

/* Tests opening a synthetic CLFS store via BFIO and exercising store/container/stream/record functions
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_synthetic(
     void )
{
	uint8_t container_data[ 1024 ];

	libbfio_handle_t *base_log_file_io_handle  = NULL;
	libbfio_handle_t *container_file_io_handle = NULL;
	libcerror_error_t *error                   = NULL;
	libfsclfs_container_t *container           = NULL;
	libfsclfs_internal_store_t *internal_store = NULL;
	libfsclfs_record_t *record                 = NULL;
	libfsclfs_record_value_t *record_value     = NULL;
	libfsclfs_store_t *store                   = NULL;
	libfsclfs_stream_t *stream                 = NULL;
	uint8_t *blf_data                          = NULL;
	uint8_t *record_payload                    = NULL;
	size_t record_payload_size                 = 0;
	uint32_t container_physical_number         = 0;
	int number_of_containers                   = 0;
	int number_of_streams                      = 0;
	int result                                 = 0;

	/* Build synthetic base log buffer
	 */
	blf_data = (uint8_t *) memory_allocate(
	                        sizeof( uint8_t ) * 32256 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "blf_data",
	 blf_data );

	result = fsclfs_test_store_build_synthetic_base_log(
	          blf_data,
	          32256 );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_initialize(
	          &base_log_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          base_log_file_io_handle,
	          blf_data,
	          32256,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_file_io_handle error cases
	 */
	result = libfsclfs_store_open_file_io_handle(
	          NULL,
	          base_log_file_io_handle,
	          LIBFSCLFS_OPEN_READ,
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

	result = libfsclfs_store_open_file_io_handle(
	          store,
	          NULL,
	          LIBFSCLFS_OPEN_READ,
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

	result = libfsclfs_store_open_file_io_handle(
	          store,
	          base_log_file_io_handle,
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

	/* Test valid open_file_io_handle
	 */
	result = libfsclfs_store_open_file_io_handle(
	          store,
	          base_log_file_io_handle,
	          LIBFSCLFS_OPEN_READ,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Re-opening already open store should fail
	 */
	result = libfsclfs_store_open_file_io_handle(
	          store,
	          base_log_file_io_handle,
	          LIBFSCLFS_OPEN_READ,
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

	/* Test get_number_of_containers & get_container
	 */
	result = libfsclfs_store_get_number_of_containers(
	          store,
	          &number_of_containers,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_containers",
	 number_of_containers,
	 3 );

	result = libfsclfs_store_get_container(
	          store,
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

	result = libfsclfs_container_free(
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* get_container error cases
	 */
	result = libfsclfs_store_get_container(
	          NULL,
	          0,
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_container(
	          store,
	          0,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_container(
	          store,
	          99,
	          &container,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_container_physical_number (index 0 match, forward scan, backward scan, not found)
	 */
	internal_store = (libfsclfs_internal_store_t *) store;

	result = libfsclfs_store_get_container_physical_number(
	          internal_store,
	          5,
	          &container_physical_number,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "container_physical_number",
	 container_physical_number,
	 0 );

	result = libfsclfs_store_get_container_physical_number(
	          internal_store,
	          3,
	          &container_physical_number,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "container_physical_number",
	 container_physical_number,
	 1 );

	result = libfsclfs_store_get_container_physical_number(
	          internal_store,
	          7,
	          &container_physical_number,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT32(
	 "container_physical_number",
	 container_physical_number,
	 2 );

	result = libfsclfs_store_get_container_physical_number(
	          internal_store,
	          99,
	          &container_physical_number,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test get_number_of_streams & get_stream
	 */
	result = libfsclfs_store_get_number_of_streams(
	          store,
	          &number_of_streams,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "number_of_streams",
	 number_of_streams,
	 2 );

	result = libfsclfs_store_get_stream(
	          store,
	          1,
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	/* get_stream error cases
	 */
	result = libfsclfs_store_get_stream(
	          NULL,
	          0,
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_stream(
	          store,
	          0,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_stream(
	          store,
	          0,
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Build a synthetic 1024-byte container (1 valid block at offset 0 with 1 record, 1 empty sector)
	 */
	if( memory_set(
	     container_data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	container_data[ 0 ] = 0x15;
	container_data[ 1 ] = 0x00;
	container_data[ 2 ] = 0x01;
	container_data[ 3 ] = 0x01;
	byte_stream_copy_from_uint16_little_endian(
	 &( container_data[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( container_data[ 6 ] ),
	 1 );
	/* physical_lsn = 0x0000000500000000 (offset 0)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( container_data[ 24 ] ),
	 (uint64_t) 0x0000000500000000ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( container_data[ 40 ] ),
	 112 );
	byte_stream_copy_from_uint32_little_endian(
	 &( container_data[ 104 ] ),
	 496 );

	/* Record 0 at offset 112 (size 48, data_offset 40, type DATA | LAST = 0x21, payload "ABCDEFGH")
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( container_data[ 112 ] ),
	 (uint64_t) 0x0000000500000000ULL );
	byte_stream_copy_from_uint32_little_endian(
	 &( container_data[ 112 + 24 ] ),
	 48 );
	byte_stream_copy_from_uint16_little_endian(
	 &( container_data[ 112 + 32 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( container_data[ 112 + 34 ] ),
	 40 );
	byte_stream_copy_from_uint32_little_endian(
	 &( container_data[ 112 + 36 ] ),
	 RECORD_TYPE_FLAG_IS_DATA | RECORD_TYPE_FLAG_IS_LAST );
	container_data[ 112 + 40 ] = 'A';
	container_data[ 112 + 41 ] = 'B';

	fsclfs_test_store_apply_sector_fixups(
	 container_data,
	 1,
	 496 );

	result = libbfio_memory_range_initialize(
	          &container_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          container_file_io_handle,
	          container_data,
	          1024,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_store->io_handle->region_size              = 4096;
	internal_store->io_handle->region_owner_page_offset = 1024;

	result = libfsclfs_store_open_container_file_io_handle(
	          internal_store,
	          0,
	          container_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* container_file_io_handle is now owned by internal_store->container_file_io_pool
	 */
	container_file_io_handle = NULL;

	/* Test reading record via stream 0 (direct offset path)
	 */
	result = libfsclfs_store_get_record_value_by_logical_lsn(
	          internal_store,
	          0,
	          5,
	          0,
	          0,
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record_value",
	 record_value );

	result = libfsclfs_record_value_free(
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading record via stream 1 (owner-page scan path + libfsclfs_stream_get_record_by_lsn)
	 */
	result = libfsclfs_stream_get_record_by_lsn(
	          stream,
	          (uint64_t) 0x0000000500000000ULL,
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	result = libfsclfs_record_get_data(
	          record,
	          &record_payload,
	          &record_payload_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "record_payload_size",
	 record_payload_size,
	 (size_t) 8 );

	FSCLFS_TEST_ASSERT_EQUAL_UINT8(
	 "record_payload[ 0 ]",
	 record_payload[ 0 ],
	 'A' );

	result = libfsclfs_record_free(
	          &record,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_stream_free(
	          &stream,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libfsclfs_store_open_containers without basename and with basename
	 */
	result = libfsclfs_store_open_containers(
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

	result = libfsclfs_store_open_containers(
	          store,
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

	result = libfsclfs_store_set_basename(
	          (libfsclfs_internal_store_t *) store,
	          "/nonexistent_dir/",
	          17,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfsclfs_store_open_containers(
	          store,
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

	/* Test libfsclfs_store_open_container and open_container_wide with nonexistent path
	 */
	result = libfsclfs_store_open_container(
	          (libfsclfs_internal_store_t *) store,
	          1,
	          "/nonexistent_dir/c1.dat",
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

	result = libfsclfs_store_open_container_wide(
	          (libfsclfs_internal_store_t *) store,
	          1,
	          L"/nonexistent_dir/c1.dat",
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

	/* Test store_close and store_free
	 */
	result = libfsclfs_store_close(
	          store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &base_log_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 blf_data );

	blf_data = NULL;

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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	if( container_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &container_file_io_handle,
		 NULL );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	if( base_log_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &base_log_file_io_handle,
		 NULL );
	}
	if( blf_data != NULL )
	{
		memory_free(
		 blf_data );
	}
	return( 0 );
}

/* Tests the libfsclfs_store basename getter and setter functions
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_basename(
     void )
{
	char narrow_basename[ 64 ];

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_basename[ 64 ];
#endif

	libcerror_error_t *error                   = NULL;
	libfsclfs_internal_store_t *internal_store = NULL;
	libfsclfs_store_t *store                   = NULL;
	size_t basename_size                       = 0;
	int result                                 = 0;

	/* Initialize test
	 */
	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_store = (libfsclfs_internal_store_t *) store;

	/* Empty basename returns 0
	 */
	result = libfsclfs_store_get_basename_size(
	          internal_store,
	          &basename_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfsclfs_store_get_basename(
	          internal_store,
	          narrow_basename,
	          64,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Set and get narrow basename
	 */
	result = libfsclfs_store_set_basename(
	          internal_store,
	          "test_store",
	          10,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_store_get_basename_size(
	          internal_store,
	          &basename_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 11 );

	result = libfsclfs_store_get_basename(
	          internal_store,
	          narrow_basename,
	          64,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Re-set basename (frees previous basename)
	 */
	result = libfsclfs_store_set_basename(
	          internal_store,
	          "other",
	          5,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Narrow error cases
	 */
	result = libfsclfs_store_get_basename_size(
	          NULL,
	          &basename_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename_size(
	          internal_store,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename(
	          NULL,
	          narrow_basename,
	          64,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename(
	          internal_store,
	          NULL,
	          64,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename(
	          internal_store,
	          narrow_basename,
	          2,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_set_basename(
	          NULL,
	          "test",
	          4,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_set_basename(
	          internal_store,
	          NULL,
	          4,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test replacing existing basename
	 */
	result = libfsclfs_store_set_basename(
	          internal_store,
	          "replaced",
	          8,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	/* Set and get wide basename
	 */
	result = libfsclfs_store_set_basename_wide(
	          internal_store,
	          L"wide_store",
	          10,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_store_get_basename_size_wide(
	          internal_store,
	          &basename_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_EQUAL_SIZE(
	 "basename_size",
	 basename_size,
	 (size_t) 11 );

	result = libfsclfs_store_get_basename_wide(
	          internal_store,
	          wide_basename,
	          64,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Wide error cases
	 */
	result = libfsclfs_store_get_basename_size_wide(
	          NULL,
	          &basename_size,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename_size_wide(
	          internal_store,
	          NULL,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename_wide(
	          NULL,
	          wide_basename,
	          64,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename_wide(
	          internal_store,
	          NULL,
	          64,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_get_basename_wide(
	          internal_store,
	          wide_basename,
	          2,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_set_basename_wide(
	          NULL,
	          L"test",
	          4,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libfsclfs_store_set_basename_wide(
	          internal_store,
	          NULL,
	          4,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test replacing existing wide basename
	 */
	result = libfsclfs_store_set_basename_wide(
	          internal_store,
	          L"wide2",
	          5,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Clean up (also exercises freeing internal_store->basename)
	 */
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
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

/* Tests the libfsclfs_store_open_containers_file_io_pool function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_open_containers_file_io_pool(
     void )
{
	uint8_t container_data[ 512 ];

	libbfio_handle_t *base_log_file_io_handle  = NULL;
	libbfio_handle_t *container_file_io_handle = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libcerror_error_t *error                   = NULL;
	libfsclfs_store_t *store                   = NULL;
	uint8_t *blf_data                          = NULL;
	int entry_index                            = 0;
	int result                                 = 0;

	/* Build synthetic base log buffer
	 */
	blf_data = (uint8_t *) memory_allocate(
	                        sizeof( uint8_t ) * 32256 );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "blf_data",
	 blf_data );

	result = fsclfs_test_store_build_synthetic_base_log(
	          blf_data,
	          32256 );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( memory_set(
	     container_data,
	     0,
	     512 ) == NULL )
	{
		goto on_error;
	}
	result = libbfio_memory_range_initialize(
	          &base_log_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          base_log_file_io_handle,
	          blf_data,
	          32256,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          0,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_store_initialize(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: NULL store, unopened store
	 */
	result = libfsclfs_store_open_containers_file_io_pool(
	          NULL,
	          file_io_pool,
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

	result = libfsclfs_store_open_containers_file_io_pool(
	          store,
	          file_io_pool,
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

	/* Open store
	 */
	result = libfsclfs_store_open_file_io_handle(
	          store,
	          base_log_file_io_handle,
	          LIBFSCLFS_OPEN_READ,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: NULL pool, empty pool
	 */
	result = libfsclfs_store_open_containers_file_io_pool(
	          store,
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

	result = libfsclfs_store_open_containers_file_io_pool(
	          store,
	          file_io_pool,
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

	/* Append already-open base_log_file_io_handle and unopened container_file_io_handle to pool
	 */
	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          base_log_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	base_log_file_io_handle = NULL;

	result = libbfio_memory_range_initialize(
	          &container_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          container_file_io_handle,
	          container_data,
	          512,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_append_handle(
	          file_io_pool,
	          &entry_index,
	          container_file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	container_file_io_handle = NULL;

	/* Test valid open_containers_file_io_pool
	 */
	result = libfsclfs_store_open_containers_file_io_pool(
	          store,
	          file_io_pool,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: container file IO pool already exists
	 */
	result = libfsclfs_store_open_containers_file_io_pool(
	          store,
	          file_io_pool,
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
	result = libfsclfs_store_close(
	          store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test duplicate block descriptor block_number error case (no leak)
	 */
	result = fsclfs_test_store_build_synthetic_base_log(
	          blf_data,
	          32256 );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( blf_data[ 188 + 24 + 20 ] ),
	 0 );

	result = libbfio_memory_range_initialize(
	          &base_log_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          base_log_file_io_handle,
	          blf_data,
	          32256,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_store_open_file_io_handle(
	          store,
	          base_log_file_io_handle,
	          LIBFSCLFS_OPEN_READ,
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

	result = libbfio_handle_free(
	          &base_log_file_io_handle,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfsclfs_store_free(
	          &store,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 blf_data );

	blf_data = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( container_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &container_file_io_handle,
		 NULL );
	}
	if( base_log_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &base_log_file_io_handle,
		 NULL );
	}
	if( blf_data != NULL )
	{
		memory_free(
		 blf_data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

/* Tests the libfsclfs_store_open, libfsclfs_store_open_wide and
 * libfsclfs_store_open_containers functions error cases
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_open_errors(
     void )
{
	libcerror_error_t *error = NULL;
	libfsclfs_store_t *store = NULL;
	int result               = 0;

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

	/* Test libfsclfs_store_open error cases
	 */
	result = libfsclfs_store_open(
	          NULL,
	          "/nonexistent\\store.blf",
	          LIBFSCLFS_OPEN_READ,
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

	result = libfsclfs_store_open(
	          store,
	          NULL,
	          LIBFSCLFS_OPEN_READ,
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

	result = libfsclfs_store_open(
	          store,
	          "/nonexistent\\store.blf",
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

	result = libfsclfs_store_open(
	          store,
	          "/nonexistent\\store.blf",
	          LIBFSCLFS_ACCESS_FLAG_WRITE,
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

	result = libfsclfs_store_open(
	          store,
	          "/nonexistent\\store.blf",
	          LIBFSCLFS_OPEN_READ,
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

	/* Test libfsclfs_store_open_wide error cases
	 */
	result = libfsclfs_store_open_wide(
	          NULL,
	          L"/nonexistent\\store.blf",
	          LIBFSCLFS_OPEN_READ,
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

	result = libfsclfs_store_open_wide(
	          store,
	          NULL,
	          LIBFSCLFS_OPEN_READ,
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

	result = libfsclfs_store_open_wide(
	          store,
	          L"/nonexistent\\store.blf",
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

	result = libfsclfs_store_open_wide(
	          store,
	          L"/nonexistent\\store.blf",
	          LIBFSCLFS_ACCESS_FLAG_WRITE,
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

	result = libfsclfs_store_open_wide(
	          store,
	          L"/nonexistent\\store.blf",
	          LIBFSCLFS_OPEN_READ,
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

	/* Test libfsclfs_store_open_containers on unopened store
	 */
	result = libfsclfs_store_open_containers(
	          store,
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
	if( store != NULL )
	{
		libfsclfs_store_free(
		 &store,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

/* Tests the store functions argument error cases
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_store_argument_errors(
     void )
{
	char narrow_basename[ 64 ];

	libcerror_error_t *error               = NULL;
	libfsclfs_container_t *container       = NULL;
	libfsclfs_record_value_t *record_value = NULL;
	libfsclfs_stream_t *stream             = NULL;
	libfsclfs_store_t *store               = NULL;
	size_t basename_size                   = 0;
	uint32_t container_physical_number     = 0;
	int number_of_containers               = 0;
	int number_of_streams                  = 0;
	int result                             = 0;

	/* Test error cases with a NULL store or internal store
	 */
	result = libfsclfs_store_close(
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

	result = libfsclfs_store_signal_abort(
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

	result = libfsclfs_store_get_number_of_containers(
	          NULL,
	          &number_of_containers,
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

	result = libfsclfs_store_get_number_of_streams(
	          NULL,
	          &number_of_streams,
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

	result = libfsclfs_store_open_read(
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

	result = libfsclfs_store_read_block_descriptors(
	          NULL,
	          NULL,
	          0,
	          0,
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

	result = libfsclfs_store_read_store_metadata(
	          NULL,
	          NULL,
	          0,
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

	result = libfsclfs_store_read_container_owner_page(
	          NULL,
	          NULL,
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

	result = libfsclfs_block_read_record_values(
	          NULL,
	          NULL,
	          0,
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

	result = libfsclfs_store_get_record_value_by_logical_lsn(
	          NULL,
	          0,
	          0,
	          0,
	          0,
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

	result = libfsclfs_store_get_container_physical_number(
	          NULL,
	          0,
	          &container_physical_number,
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

	result = libfsclfs_store_set_basename(
	          NULL,
	          "test_store",
	          10,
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

	result = libfsclfs_store_get_basename(
	          NULL,
	          narrow_basename,
	          64,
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

	result = libfsclfs_store_open_container(
	          NULL,
	          0,
	          "test_store",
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

	result = libfsclfs_store_open_container_wide(
	          NULL,
	          0,
	          L"test_store",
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

	result = libfsclfs_store_set_basename_wide(
	          NULL,
	          L"test_store",
	          10,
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

	result = libfsclfs_store_get_basename_wide(
	          NULL,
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

	result = libfsclfs_store_get_basename_size_wide(
	          NULL,
	          &basename_size,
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

	/* Test error cases with an initialized store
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

	result = libfsclfs_store_open_container_file_io_handle(
	          (libfsclfs_internal_store_t *) store,
	          0,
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

	result = libfsclfs_store_get_container_physical_number(
	          (libfsclfs_internal_store_t *) store,
	          0,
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

	container = (libfsclfs_container_t *) 0x12345678UL;

	result = libfsclfs_store_get_container(
	          store,
	          0,
	          &container,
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

	stream = (libfsclfs_stream_t *) 0x12345678UL;

	result = libfsclfs_store_get_stream(
	          store,
	          0,
	          &stream,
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

	result = libfsclfs_store_get_record_value_by_logical_lsn(
	          (libfsclfs_internal_store_t *) store,
	          0,
	          99,
	          0,
	          0,
	          &record_value,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FSCLFS_TEST_ASSERT_IS_NULL(
	 "record_value",
	 record_value );

	FSCLFS_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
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
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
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
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libcerror_error_t *error   = NULL;
	libfsclfs_store_t *store   = NULL;
	system_character_t *source = NULL;
	system_integer_t option    = 0;
	int result                 = 0;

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
#if defined( HAVE_DEBUG_OUTPUT ) && defined( FSCLFS_TEST_STORE_VERBOSE )
	libfsclfs_notify_set_verbose(
	 1 );
	libfsclfs_notify_set_stream(
	 stderr,
	 NULL );
#endif /* defined( HAVE_DEBUG_OUTPUT ) && defined( FSCLFS_TEST_STORE_VERBOSE ) */

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_initialize",
	 fsclfs_test_store_initialize );

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_free",
	 fsclfs_test_store_free );

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_signal_abort",
	 fsclfs_test_store_signal_abort );

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_close",
	 fsclfs_test_store_close );

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_open_errors",
	 fsclfs_test_store_open_errors );

#if defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT )

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_synthetic",
	 fsclfs_test_store_synthetic );

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_basename",
	 fsclfs_test_store_basename );

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_open_containers_file_io_pool",
	 fsclfs_test_store_open_containers_file_io_pool );

	FSCLFS_TEST_RUN(
	 "libfsclfs_store_argument_errors",
	 fsclfs_test_store_argument_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBFSCLFS_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		FSCLFS_TEST_RUN_WITH_ARGS(
		 "libfsclfs_store_open",
		 fsclfs_test_store_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		FSCLFS_TEST_RUN_WITH_ARGS(
		 "libfsclfs_store_open_wide",
		 fsclfs_test_store_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( LIBFSCLFS_HAVE_BFIO )

		/* TODO add test for libfsclfs_store_open_file_io_handle */

#endif /* defined( LIBFSCLFS_HAVE_BFIO ) */

		FSCLFS_TEST_RUN(
		 "libfsclfs_store_close",
		 fsclfs_test_store_close );

		FSCLFS_TEST_RUN_WITH_ARGS(
		 "libfsclfs_store_open_close",
		 fsclfs_test_store_open_close,
		 source );

		/* Initialize test
		 */
		result = fsclfs_test_store_open_source(
		          &store,
		          source,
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

		/* TODO: add tests for libfsclfs_store_open_containers_file_io_pool
		 */

		FSCLFS_TEST_RUN_WITH_ARGS(
		 "libfsclfs_store_get_number_of_containers",
		 fsclfs_test_store_get_number_of_containers,
		 store );

		FSCLFS_TEST_RUN_WITH_ARGS(
		 "libfsclfs_store_get_number_of_streams",
		 fsclfs_test_store_get_number_of_streams,
		 store );

		/* Clean up
		 */
		result = fsclfs_test_store_close_source(
		          &store,
		          &error );

		FSCLFS_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "store",
		 store );

		FSCLFS_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( store != NULL )
	{
		fsclfs_test_store_close_source(
		 &store,
		 NULL );
	}
	return( EXIT_FAILURE );
}

