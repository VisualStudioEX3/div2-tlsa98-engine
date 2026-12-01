//! SYSTEM.DLL - System library for DIV Games Studio 2.
//! @copyright TLSA98 Engine (C) VisualStudioEX3, José Miguel Sánchez Fernández - 2022, 2026
//! @copyright DIV Games Studio 2 (C) Hammer Technologies, Daniel Navarro Medrano - 1998, 1999
/*!
    Engine interface.
*/

#ifndef __SYSTEM_DLL_ENGINE_H_
#define __SYSTEM_DLL_ENGINE_H_

#include <stdarg.h>
#include <string.h>
#include "TYPES.H"
#include "DIV.H"

/**
 * @brief The engine signature to identify the runtime instance.
 * @remarks Integer value that contains "TLSA" characters in hexadecimal format.
 */
#define TLSA98_ENGINE_SIGNATURE 0x544c5341

/// @brief Major engine version.
#define TLSA98_ENGINE_VERSION_MAJOR 0

/// @brief Minor engine version.
#define TLSA98_ENGINE_VERSION_MINOR 1

/// @brief Revision engine version.
#define TLSA98_ENGINE_VERSION_REVISION 0

/// @brief Default function success result.
#define RESULT_OK 0

/// @brief Default function error result.
#define RESULT_ERROR -1

/// @brief Service id type.
typedef int service_id_t;

typedef bool (*register_service_f)(const service_id_t, const void *);
typedef const void *(*get_service_f)(const service_id_t);
typedef int (*get_registered_services_count)();

/// @brief Service provider.
typedef struct
{
    /**
     * @brief Registers a new service.
     * @param id Unique id used to identify the service.
     * @param service Pointer to the service.
     * @return Returns [false] if a service is already registered with this id, [true] otherwise.
     */
    const register_service_f add;

    /**
     * @brief Gets the service instance.
     * @param id The service id.
     * @return Returns the pointer to the service, [NULL] if the id is not found.
     */
    const get_service_f get;

    /**
     * @brief Gets the number of registered services.
     * @return Returns the number of registered services in the container.
     */
    const get_registered_services_count count;
} service_provider_t;

typedef void (*assert_message_f)(bool, string, string);
typedef void (*assert_message_args_f)(bool, string, string, ...);

/// @brief Diagnostic functions.
typedef struct
{
    /**
     * @brief Asserts a condition.
     * @param condition Condition to assert.
     * @param expression String representation of the expresion to assert.
     * @param message Optional. Message to log with the diagnostic data.
     * @remarks Use [assert] macro instead.
     */
    const assert_message_f assertMessage;

    /**
     * @brief Asserts a condition.
     * @param condition Condition to assert.
     * @param expression String representation of the expresion to assert.
     * @param message Optional. Message to log with the diagnostic data.
     * @param args Optional values to formatted into message.
     * @remarks Use [assertm] macro instead.
     */
    const assert_message_args_f assertMessageArgs;
} debug_t;

/**
 * @brief TLSA98 Engine main interface.
 * @remarks This interface exposes the main access to engine services and other relevant data or implementations across the different engine libraries. The struct setup is designed to remplace the DIV Games Studio _net struct, occuping the same space.
 */
typedef struct
{
    /**
     * @brief Interface signature.
     * @remarks Use it to check if the pointer address this interface and avoid errors if the engine is not properly initialized.
     */
    const int signature;

    /**
     * @brief Engine version.
     * @remarks Identifies the engine version. Use it to ensure if your code is compatible with the engine version.
     */
    const version_t *version;

    /// @brief Engine services provider.
    const service_provider_t *services;

    /// @brief Diagnostic functions.
    const debug_t *debug;
} tlsa98_engine_t;

/**
 * @brief Gets the TLSA98 Engine runtime instance.
 * @remarks MS-DOS does not supports dynamic link libraries (DLLs) like Windows systems. DIV Games Studio implements a custom system to map Windows COM DLLs functions, but not supports to comunicate between them. These DLLs works as isolated libraries only visibles by DIV Games Studio runtime.
 *
 * As a solution to share the services between different DLLs, not only with DIV Games Studio runtime, we used a little trick to store the service provider and another data directly in the DIV Games Studio runtime memory session, using one of the unused structures like [_net] (because this project not require the network system).
 *
 * In this case, the [_net] struct memory is reserved in the DIV Games Studio runtime memory but not initialized until the game code tries to initialize the network system. This allow us to use this memory to store the pointer to the main engine interface, and be accessible for all DLLs that uses the [SYSTEM.H] header file.
 */
#define engine ((tlsa98_engine_t *)((void *)NET))

/**
 * @brief Returns [true] if engine instance signature matches with header definition signature, [false] otherwise.
 */
#define TLSA98_ENGINE_SIGNATURE_EQUALS (engine->signature == TLSA98_ENGINE_SIGNATURE)

/**
 * @brief Checks if engine instance major and minor version are major or equal than major and minor parameters.
 * @param _major Required major version.
 * @param _minor Required minor version.
 * @return Returns [true] if engine instance major and minor version are major or equal than requiured [_major] and [_minor] parameters, [false] otherwise.
 */
#define TLSA98_ENGINE_VERSION_MAJOR_OR_EQUALS(_major, _minor) (engine->version->major >= _major && engine->version->minor >= _minor)

/**
 * @brief Allocates a defined amount of bytes of uninitialized storage.
 * @param size Number of bytes to allocate.
 * @returns Returns the pointer to the beginning of newly allocated memory, or [NULL] in case of error.
 * @remarks This macro is a replace of the standard malloc() function using the exported version by DIV runtime.
 */
#define malloc(size) div_malloc(size)

/**
 * @brief Deallocates the space previously allocated.
 * @param ptr Pointer to the memory to deallocate.
 * @remarks This macro is a replace of the standard free() function using the exported version by DIV runtime.
 */
#define free(ptr) div_free(ptr)

/**
 * @brief Opens a file.
 * @param filename File name to associate the file stream to.
 * @param mode A null-terminated character string determining [file access mode](https://en.cppreference.com/c/io/fopen#File_access_flags).
 * @returns Returns a pointer to the file stream associated with that file, or [NULL] in case of error.
 * @remarks This macro is a replace of the standard fopen() function using the exported version by DIV runtime.
 */
#define fopen(filename, mode) div_fopen(filename, mode)

/**
 * @brief Closes a file.
 * @param file The file stream to close.
 * @remarks This macro is a replace of the standard fclose() function using the exported version by DIV runtime.
 */
#define fclose(file) div_fclose(file)

/**
 * @brief Gets the size of an array.
 * @param array Array to measure.
 * @return Returns the array size.
 */
#define arraylen(array) sizeof(array) / sizeof(array[0])

/**
 * @brief Custom implementation of ANSI C99 va_copy macro.
 * @remarks Watcom C++ 10.6 (C89/ANSI C) not implements [va_copy] macro.
 */
#define va_copy(dst, src) memcpy((void *)dst, (void *)src, sizeof(va_list))

/**
 * @brief Registers a new service.
 * @param id Unique id used to identify the service.
 * @param service Pointer to the service.
 * @return Returns [false] if a service is already registered with this id, [true] otherwise.
 * @remarks Shortcut to [engine->services->add] function.
 */
#define addService(id, service) engine->services->add(id, service)

/**
 * @brief Gets the service instance.
 * @param id The service id.
 * @return Returns the pointer to the service, [NULL] if the id is not found.
 * @remarks Shortcut to [engine->services->get] function.
 */
#define getService(id) engine->services->get(id)

/**
 * @brief Gets next parameter as integer value from an exported DIV function.
 * @return Returns [int] value.
 * @remarks Remember that parameters are readed from a stack, from last to first.
 */
#define div_readIntParameter() getparm()

/**
 * @brief Gets next parameter as string pointer from an exported DIV function.
 * @return Returns [char] pointer.
 * @remarks Remember that parameters are readed from a stack, from last to first.
 */
#define div_readStringParameter() (string)(&mem[text_offset + getparm()])

/**
 * @brief Gets next parameter as struct pointer from an exported DIV function.
 * @return Returns pointer to the struct.
 * @remarks Remember that parameters are readed from a stack, from last to first.
 */
#define div_readStructParameter() (void *)(&mem[getparm()])

/**
 * @brief Finalizes and setup the return value of an exported DIV function.
 * @param value Integer value to return.
 * @remarks This functions always must be called at the end of an exported function to DIV program.
 */
#define div_return(value) retval(value)

/**
 * @brief Evaluates a condition and terminates the execution if it fails.
 * @param expr Expression to evaluate.
 * @remarks This macro defines a custom version of the standard assert macro, thats output the diagnostic data if [NDEBUG] is not defined on our file logger.
 *
 * Using this example:
 * ```assert(2 + 2 == 5);```
 *
 * The output message sender to logger is formatted as follow:
 * "2026-10-14 19:28:18 | CRITICAL | foo.c:42: 2 + 2 == 5"
 *
 * If [NDEBUG] macro is defined, the diagnostic data is omited:
 * "2026-10-14 19:28:18 | CRITICAL | Assertion failed!"
 *
 * IMPORTANT: In TLSA98 Engine, by design, this macro always terminates the execution of the program, even if [NDEBUG] macro is defined. Use this assertion macro to define break points (in a meaning of terminate the execution) on critical conditions in case of error.
 */
#define assert(expr) engine->debug->assertMessage(expr, #expr, NULL)

/**
 * @brief Evaluates a condition and terminates the execution if it fails.
 * @param expr Expression to evaluate.
 * @param message Message to log in case of assertion failed.
 * @remarks This macro defines a custom version of the standard assert macro, thats output a message (and the diagnostic data if [NDEBUG] is not defined) on our file logger.
 *
 * Using this example:
 * ```assertm(2 + 2 == 5, "It's not 1984!");```
 *
 * The output message sender to logger is formatted as follow:
 * "2026-10-14 19:28:18 | CRITICAL | It's not 1984! | foo.c:42: 2 + 2 == 5"
 *
 * If [NDEBUG] macro is defined, the diagnostic data is omited:
 * "2026-10-14 19:28:18 | CRITICAL | It's not 1984!"
 *
 * IMPORTANT: In TLSA98 Engine, by design, this macro always terminates the execution of the program, even if [NDEBUG] macro is defined. Use this assertion macro to define break points (in a meaning of terminate the execution) on critical conditions in case of error.
 */
#define assertm(expr, message) engine->debug->assertMessage(expr, #expr, message)

/**
 * @brief Evaluates a condition and terminates the execution if it fails.
 * @param expr Expression to evaluate.
 * @param message Message to log in case of assertion failed.
 * @param arg1 Argument 1 to format the message.
 * @related assertm
 */
#define assertm1(expr, message, arg1) engine->debug->assertMessage(expr, #expr, message, arg1)

/**
 * @brief Evaluates a condition and terminates the execution if it fails.
 * @param expr Expression to evaluate.
 * @param message Message to log in case of assertion failed.
 * @param arg1 Argument 1 to format the message.
 * @param arg2 Argument 2 to format the message.
 * @related assertm
 */
#define assertm2(expr, message, arg1, arg2) engine->debug->assertMessage(expr, #expr, message, arg1, arg2)

/**
 * @brief Evaluates a condition and terminates the execution if it fails.
 * @param expr Expression to evaluate.
 * @param message Message to log in case of assertion failed.
 * @param arg1 Argument 1 to format the message.
 * @param arg2 Argument 2 to format the message.
 * @param arg3 Argument 3 to format the message.
 * @related assertm
 */
#define assertm3(expr, message, arg1, arg2, arg3) engine->debug->assertMessage(expr, #expr, message, arg1, arg2, arg3)

#endif
