/*
 * OSS-Fuzz target for libfsclfs record type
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libfsclfs.h"

#if !defined( LIBFSCLFS_HAVE_BFIO )

/* Opens a store using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBFSCLFS_EXTERN \
int libfsclfs_store_open_file_io_handle(
     libfsclfs_store_t *store,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libfsclfs_error_t **error );

/* Opens the containers using a Basic File IO (bfio) pool
 * Returns 1 if successful or -1 on error
 */
LIBFSCLFS_EXTERN \
int libfsclfs_store_open_containers_file_io_pool(
     libfsclfs_store_t *store,
     libbfio_pool_t *file_io_pool,
     libfsclfs_error_t **error );

#endif /* !defined( LIBFSCLFS_HAVE_BFIO ) */

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	libbfio_handle_t *container_file_io_handle = NULL;
	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libfsclfs_record_t *record                 = NULL;
	libfsclfs_store_t *store                   = NULL;
	libfsclfs_stream_t *stream                 = NULL;
	uint8_t *record_data                       = NULL;
	size_t record_data_size                    = 0;
	uint64_t base_lsn                          = 0;
	uint64_t last_lsn                          = 0;
	uint64_t previous_lsn                      = 0;
	uint64_t record_lsn                        = 0;
	uint64_t undo_next_lsn                     = 0;
	uint32_t record_type                       = 0;
	uint16_t record_flags                      = 0;
	int entry_index                            = 0;
	int lsn_iterator                           = 0;
	int number_of_streams                      = 0;
	int read_iterator                          = 0;
	int result                                 = 0;
	int stream_index                           = 0;

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libbfio_pool_initialize(
	     &file_io_pool,
	     0,
	     0,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsclfs_store_initialize(
	     &store,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libfsclfs_store_open_file_io_handle(
	     store,
	     file_io_handle,
	     LIBFSCLFS_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libfsclfs_store;
	}
	if( libbfio_pool_append_handle(
	     file_io_pool,
	     &entry_index,
	     file_io_handle,
	     LIBBFIO_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libfsclfs_store;
	}
	/* The file IO pool takes over management of the file IO handle
	 */
	file_io_handle = NULL;

	if( size > 32256 )
	{
		if( libbfio_memory_range_initialize(
		     &container_file_io_handle,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_store;
		}
		if( libbfio_memory_range_set(
		     container_file_io_handle,
		     (uint8_t *) &( data[ 32256 ] ),
		     size - 32256,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_store;
		}
		if( libbfio_pool_append_handle(
		     file_io_pool,
		     &entry_index,
		     container_file_io_handle,
		     LIBBFIO_OPEN_READ,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_store;
		}
		/* The file IO pool takes over management of the container file IO handle
		 */
		container_file_io_handle = NULL;
	}
	if( libfsclfs_store_open_containers_file_io_pool(
	     store,
	     file_io_pool,
	     NULL ) != 1 )
	{
		goto on_error_libfsclfs_store;
	}
	if( libfsclfs_store_get_number_of_streams(
	     store,
	     &number_of_streams,
	     NULL ) != 1 )
	{
		goto on_error_libfsclfs_store;
	}
	for( stream_index = 0;
	     stream_index < number_of_streams;
	     stream_index++ )
	{
		if( stream_index >= 4 )
		{
			break;
		}
		if( libfsclfs_store_get_stream(
		     store,
		     stream_index,
		     &stream,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_store;
		}
		if( libfsclfs_stream_get_base_lsn(
		     stream,
		     &base_lsn,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_stream;
		}
		if( libfsclfs_stream_get_last_lsn(
		     stream,
		     &last_lsn,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_stream;
		}
		for( lsn_iterator = 0;
		     lsn_iterator < 2;
		     lsn_iterator++ )
		{
			if( lsn_iterator == 0 )
			{
				record_lsn = base_lsn;
			}
			else
			{
				if( last_lsn == base_lsn )
				{
					break;
				}
				record_lsn = last_lsn;
			}
			for( read_iterator = 0;
			     read_iterator < 16;
			     read_iterator++ )
			{
				if( ( record_lsn == 0 )
				 || ( record_lsn == (uint64_t) 0xffffffffUL )
				 || ( record_lsn == (uint64_t) 0xffffffff00000000ULL ) )
				{
					break;
				}
				result = libfsclfs_stream_get_record_by_lsn(
				          stream,
				          record_lsn,
				          &record,
				          NULL );

				if( result != 1 )
				{
					break;
				}
				if( libfsclfs_record_get_type(
				     record,
				     &record_type,
				     NULL ) != 1 )
				{
					goto on_error_libfsclfs_record;
				}
				if( libfsclfs_record_get_flags(
				     record,
				     &record_flags,
				     NULL ) != 1 )
				{
					goto on_error_libfsclfs_record;
				}
				if( libfsclfs_record_get_previous_lsn(
				     record,
				     &previous_lsn,
				     NULL ) != 1 )
				{
					goto on_error_libfsclfs_record;
				}
				if( libfsclfs_record_get_undo_next_lsn(
				     record,
				     &undo_next_lsn,
				     NULL ) != 1 )
				{
					goto on_error_libfsclfs_record;
				}
				if( libfsclfs_record_get_data(
				     record,
				     &record_data,
				     &record_data_size,
				     NULL ) != 1 )
				{
					goto on_error_libfsclfs_record;
				}
				libfsclfs_record_free(
				 &record,
				 NULL );

				if( previous_lsn == record_lsn )
				{
					break;
				}
				record_lsn = previous_lsn;
			}
		}
		libfsclfs_stream_free(
		 &stream,
		 NULL );
	}
	libfsclfs_store_close(
	 store,
	 NULL );

on_error_libfsclfs_record:
	if( record != NULL )
	{
		libfsclfs_record_free(
		 &record,
		 NULL );
	}
on_error_libfsclfs_stream:
	if( stream != NULL )
	{
		libfsclfs_stream_free(
		 &stream,
		 NULL );
	}
on_error_libfsclfs_store:
	libfsclfs_store_free(
	 &store,
	 NULL );

on_error_libbfio:
	/* Note that on error the store still has a reference to file_io_pool
	 * that will be closed. Therefore the file IO pool and handles need to
	 * be freed after closing or freeing the store.
	 */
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

} /* extern "C" */
