/*
 * Tools output functions test program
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

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "fsclfs_test_libcerror.h"
#include "fsclfs_test_macros.h"
#include "fsclfs_test_unused.h"

#include "../fsclfstools/fsclfstools_output.h"

/* Tests the fsclfstools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = fsclfstools_output_initialize(
	          _IONBF,
	          &error );

	FSCLFS_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	return( 0 );
}

/* Tests the fsclfstools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "fsclfs_test_tools_output.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	fsclfstools_output_copyright_fprint(
	 stream );

	/* Test invocation with a NULL stream
	 */
	fsclfstools_output_copyright_fprint(
	 NULL );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the fsclfstools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "fsclfs_test_tools_output.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	fsclfstools_output_version_fprint(
	 stream,
	 "fsclfsinfo" );

	/* Test invocation with NULL arguments
	 */
	fsclfstools_output_version_fprint(
	 NULL,
	 "fsclfsinfo" );

	fsclfstools_output_version_fprint(
	 stream,
	 NULL );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the fsclfstools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int fsclfs_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test invocation of function only
	 */
	stream = file_stream_open(
	          "fsclfs_test_tools_output.log",
	          FILE_STREAM_OPEN_WRITE );

	if( stream == NULL )
	{
		return( 0 );
	}
	fsclfstools_output_version_detailed_fprint(
	 stream,
	 "fsclfsinfo" );

	/* Test invocation with NULL arguments
	 */
	fsclfstools_output_version_detailed_fprint(
	 NULL,
	 "fsclfsinfo" );

	fsclfstools_output_version_detailed_fprint(
	 stream,
	 NULL );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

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

	FSCLFS_TEST_RUN(
	 "fsclfstools_output_initialize",
	 fsclfs_test_tools_output_initialize );

	FSCLFS_TEST_RUN(
	 "fsclfstools_output_copyright_fprint",
	 fsclfs_test_tools_output_copyright_fprint );

	FSCLFS_TEST_RUN(
	 "fsclfstools_output_version_fprint",
	 fsclfs_test_tools_output_version_fprint );

	FSCLFS_TEST_RUN(
	 "fsclfstools_output_version_detailed_fprint",
	 fsclfs_test_tools_output_version_detailed_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

