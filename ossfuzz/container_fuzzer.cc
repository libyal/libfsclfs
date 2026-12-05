/*
 * OSS-Fuzz target for libfsclfs container type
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
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libbfio_handle_t *container_file_io_handle = NULL;
	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libfsclfs_container_t *container           = NULL;
	libfsclfs_store_t *store                   = NULL;
	size64_t container_size                    = 0;
	size_t string_size                         = 0;
	int container_index                        = 0;
	int entry_index                            = 0;
	int number_of_containers                   = 0;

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
	if( libfsclfs_store_get_number_of_containers(
	     store,
	     &number_of_containers,
	     NULL ) != 1 )
	{
		goto on_error_libfsclfs_store;
	}
	for( container_index = 0;
	     container_index < number_of_containers;
	     container_index++ )
	{
		if( container_index >= 4 )
		{
			break;
		}
		if( libfsclfs_store_get_container(
		     store,
		     container_index,
		     &container,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_store;
		}
		if( libfsclfs_container_get_size(
		     container,
		     &container_size,
		     NULL ) != 1 )
		{
			goto on_error_libfsclfs_container;
		}
		if( libfsclfs_container_get_utf8_name_size(
		     container,
		     &string_size,
		     NULL ) == 1 )
		{
			libfsclfs_container_get_utf8_name(
			 container,
			 utf8_string,
			 64,
			 NULL );
		}
		if( libfsclfs_container_get_utf16_name_size(
		     container,
		     &string_size,
		     NULL ) == 1 )
		{
			libfsclfs_container_get_utf16_name(
			 container,
			 utf16_string,
			 64,
			 NULL );
		}
		libfsclfs_container_free(
		 &container,
		 NULL );
	}
	libfsclfs_store_close(
	 store,
	 NULL );

on_error_libfsclfs_container:
	if( container != NULL )
	{
		libfsclfs_container_free(
		 &container,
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
