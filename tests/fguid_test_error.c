/*
 * Library error functions test program
 *
 * Copyright (C) 2010-2027, Joachim Metz <joachim.metz@gmail.com>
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

#include "fguid_test_libfguid.h"
#include "fguid_test_macros.h"
#include "fguid_test_unused.h"

/* Tests the libfguid_error_free function
 * Returns 1 if successful or 0 if not
 */
int fguid_test_error_free(
     void )
{
	/* Test invocation of function only
	 */
	libfguid_error_free(
	 NULL );

	return( 1 );
}

/* Tests the libfguid_error_fprint function
 * Returns 1 if successful or 0 if not
 */
int fguid_test_error_fprint(
     void )
{
	/* Test invocation of function only
	 */
	libfguid_error_fprint(
	 NULL,
	 NULL );

	return( 1 );
}

/* Tests the libfguid_error_sprint function
 * Returns 1 if successful or 0 if not
 */
int fguid_test_error_sprint(
     void )
{
	/* Test invocation of function only
	 */
	libfguid_error_sprint(
	 NULL,
	 NULL,
	 0 );

	return( 1 );
}

/* Tests the libfguid_error_backtrace_fprint function
 * Returns 1 if successful or 0 if not
 */
int fguid_test_error_backtrace_fprint(
     void )
{
	/* Test invocation of function only
	 */
	libfguid_error_backtrace_fprint(
	 NULL,
	 NULL );

	return( 1 );
}

/* Tests the libfguid_error_backtrace_sprint function
 * Returns 1 if successful or 0 if not
 */
int fguid_test_error_backtrace_sprint(
     void )
{
	/* Test invocation of function only
	 */
	libfguid_error_backtrace_sprint(
	 NULL,
	 NULL,
	 0 );

	return( 1 );
}

/* Tests the libfguid_error_sprint and libfguid_error_backtrace_sprint functions with an error that consists of 2 messages
 * Returns 1 if successful or 0 if not
 */
int fguid_test_error_with_error_set(
     void )
{
	char string[ 512 ];

	const char first_message[] = "libfguid_identifier_copy_from_utf8_string_with_index: invalid identifier.";
	const char last_message[]  = "libfguid_identifier_copy_from_utf8_string: unable to copy identifier from UTF-8 string.";
	libfguid_error_t *error    = NULL;
	int print_count            = 0;
	int result                 = 0;

	/* Initialize test
	 */
	result = libfguid_identifier_copy_from_utf8_string(
	          NULL,
	          NULL,
	          0,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	FGUID_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	FGUID_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	/* Test printing the last message
	 */
	print_count = libfguid_error_sprint(
	               error,
	               string,
	               512 );

	FGUID_TEST_ASSERT_GREATER_THAN_INT(
	 "print_count",
	 print_count,
	 0 );

	result = memory_compare(
	          string,
	          last_message,
	          sizeof( last_message ) );

	FGUID_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfguid_error_sprint(
	          error,
	          string,
	          1 );

	FGUID_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test printing all messages, which starts with the first message and is longer than the last message
	 */
	result = libfguid_error_backtrace_sprint(
	          error,
	          string,
	          512 );

	FGUID_TEST_ASSERT_GREATER_THAN_INT(
	 "result",
	 result,
	 print_count );

	result = memory_compare(
	          string,
	          first_message,
	          sizeof( first_message ) - 1 );

	FGUID_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libfguid_error_backtrace_sprint(
	          error,
	          string,
	          1 );

	FGUID_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Clean up
	 */
	libfguid_error_free(
	 &error );

	FGUID_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libfguid_error_free(
		 &error );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc FGUID_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] FGUID_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc FGUID_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] FGUID_TEST_ATTRIBUTE_UNUSED )
#endif
{
	FGUID_TEST_UNREFERENCED_PARAMETER( argc )
	FGUID_TEST_UNREFERENCED_PARAMETER( argv )

	FGUID_TEST_RUN(
	 "libfguid_error_free",
	 fguid_test_error_free );

	FGUID_TEST_RUN(
	 "libfguid_error_fprint",
	 fguid_test_error_fprint );

	FGUID_TEST_RUN(
	 "libfguid_error_sprint",
	 fguid_test_error_sprint );

	FGUID_TEST_RUN(
	 "libfguid_error_backtrace_fprint",
	 fguid_test_error_backtrace_fprint );

	FGUID_TEST_RUN(
	 "libfguid_error_backtrace_sprint",
	 fguid_test_error_backtrace_sprint );

	FGUID_TEST_RUN(
	 "libfguid_error_with_error_set",
	 fguid_test_error_with_error_set );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

