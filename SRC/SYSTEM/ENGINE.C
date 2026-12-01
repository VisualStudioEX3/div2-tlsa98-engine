//! SYSTEM.DLL - System library for DIV Games Studio 2.
//! @copyright TLSA98 Engine (C) VisualStudioEX3, José Miguel Sánchez Fernández - 2022, 2026
//! @copyright DIV Games Studio 2 (C) Hammer Technologies, Daniel Navarro Medrano - 1998, 1999
/*!
    Engine interface.
*/

#include <assert.h>
#undef assert

#define GLOBALS
#include "H/ENGINE.H"
#include "H/FILELOG.H"
#include "H/SERVICES/MEM.H"
#include "H/SERVICES/STRING.H"
#include "H/SERVICES/DATETIME.H"
#include "H/SERVICES/LOGGER.H"

typedef struct
{
    register_service_f add;
    get_service_f get;
    get_registered_services_count count;
} _service_provider_t;

typedef struct
{
    service_id_t id;
    void *service;
} service_t;

typedef struct
{
    assert_message_f assertMessage;
    assert_message_args_f assertMessageArgs;
} _debug_t;

typedef struct
{
    int signature;
    version_t *version;
    _service_provider_t *services;
    _debug_t *debug;
} _tlsa98_engine_t;

static int servicesCount = 0;
static service_t *servicesContainer;
static _tlsa98_engine_t *_engine;

// Debug functions //

static void assertMessage(const bool condition, const string expr, const string message)
{
    if (!condition)
    {
#ifndef NDEBUG
        if (message == NULL)
            logMessage(LOG_CRITICAL, "%s:%d: %s", __FILE__, __LINE__, expr);
        else
            logMessage(LOG_CRITICAL, "%s | %s:%d: %s", message, __FILE__, __LINE__, expr);

        __assert(0, expr, __FILE__, __LINE__);
#else
        logMessage(LOG_CRITICAL, message == NULL ? "Assertion failed!" : message);
        abort();
#endif
    }
}

static void assertMessageArgs(const bool condition, const string expr, const string message, ...)
{
    string assertMessageBuffer[768];

    if (!condition)
    {
        va_list args;

        va_start(args, message);
        vsprintf(*assertMessageBuffer, message, args);
        va_end(args);

        assertMessage(false, expr, message);
    }
}

#define _assert(expr) assertMessage(expr, #expr, NULL)
#define _assertm(expr, message) assertMessage(expr, #expr, message);
#define _assertm1(expr, message, arg1) assertMessageArgs(expr, #expr, message, arg1);
#define _assertm2(expr, message, arg1, arg2) assertMessageArgs(expr, #expr, message, arg1, arg2);
#define _assertm3(expr, message, arg1, arg2, arg3) assertMessageArgs(expr, #expr, message, arg1, arg2, arg3);

// Service provider //

static int getServiceProviderCount()
{
    return servicesCount;
}

static const void *findService(const service_id_t id)
{
    int i;

    logMessage(LOG_DEBUG, "Request service %d...", id);

    for (i = 0; i < servicesCount; i++)
    {
        if (servicesContainer[i].id == id)
        {
            logMessage(LOG_DEBUG, "Service %d found.", id);

            return servicesContainer[i].service;
        }
    }

    logMessage(LOG_DEBUG, "Service %d not found.", id);

    return NULL;
}

static const void *_getService(const service_id_t id)
{
    const void *service = findService(id);

    _assertm1(findService(id) != NULL, "Service with id %d not found.", id);

    return service;
}

static service_t *createNewServiceSlot()
{
    size_t size = sizeof(service_t) * ++servicesCount;
    service_t *resizedContainer = malloc(size);

    _assertm(memmove(resizedContainer, servicesContainer, size) != NULL, "Error creating new service slot.");
    free(servicesContainer);

    servicesContainer = resizedContainer;

    logMessage(LOG_DEBUG, "Service slot created. Services container slots: %d", servicesCount);

    return (service_t *)&servicesContainer[servicesCount - 1];
}

static void registerService(const service_id_t id, const void *service)
{
    _assertm1(findService(id) == NULL, "Service with id %d already registered.", id);

    logMessage(LOG_DEBUG, "Registering service with id %d...", id);
    {
        service_t *slot = createNewServiceSlot();

        slot->id = id;
        slot->service = (void *)service;
    }
    logMessage(LOG_DEBUG, "Service with id %d registered.", id);
}

void initializeServiceProvider()
{
    // Create and initialize the service provider:
    _engine->services = malloc(sizeof(_service_provider_t));
    {
        _engine->services->add = registerService;
        _engine->services->get = _getService;
        _engine->services->count = getServiceProviderCount;
    }
}

// Engine initialization //

static void setEngineSignature()
{
    _engine->signature = TLSA98_ENGINE_SIGNATURE;

    logMessage(LOG_INFO, "Engine signature: %#x", _engine->signature);
}

static void setEngineVersion()
{
    _engine->version = malloc(sizeof(version_t));
    {
        version_t *version = _engine->version;

        version->major = TLSA98_ENGINE_VERSION_MAJOR;
        version->minor = TLSA98_ENGINE_VERSION_MINOR;
        version->revision = TLSA98_ENGINE_VERSION_REVISION;
        version->reserved = 0;

        logMessage(LOG_INFO, "Engine version: %i.%i.%i", version->major, version->minor, version->revision);
    }
}

static void setEngineDebugFunctions()
{
    _engine->debug = malloc(sizeof(_debug_t));
    {
        _engine->debug->assertMessage = assertMessage;
        _engine->debug->assertMessageArgs = assertMessageArgs;
    }
}

static void initializeEngineInterface()
{
    logMessage(LOG_DEBUG, "Initializing engine interface...");

    // Used DIV.H NET struct address to share the TLSA98 Engine address location between different DLLs loaded into DIV Games Studio runtime.
    _engine = ((_tlsa98_engine_t *)(void *)NET);
    {
        memset(_engine, NULL, sizeof(_tlsa98_engine_t));

        setEngineSignature();
        setEngineVersion();
        initializeServiceProvider();
        setEngineDebugFunctions();
    }

    logMessage(LOG_DEBUG, "Engine interface initialized.");
}

static void initializeServices()
{
    logMessage(LOG_DEBUG, "Registering core services...");
    {
        registerLoggerService();
        registerMemService();
        registerStringService();
        registerDateTimeService();
    }
    logMessage(LOG_DEBUG, "Core services registered.");
}

static void initializeDIVCallbacks()
{
}

void __export divmain(COMMON_PARAMS)
{
    GLOBAL_IMPORT();

    openLogFile("Initiatizing TLSA98 Engine...");

    initializeEngineInterface();
    initializeServices();
    initializeDIVCallbacks();
}

void __export divlibrary(LIBRARY_PARAMS)
{
    // Export here all services to DIV language:
    // ...

    logMessage(LOG_INFO, "Engine initialized.");
}

void __export divend(COMMON_PARAMS)
{
    // FYI: Testing FOO.DLL we get the DIV2 runtime perform the divend calls in inverse order of the libraries are initialized. For the "terminating engine" logs and actions, maybe is a good idea to create an event of "engine termination" to do this.
    logMessage(LOG_INFO, "Terminating engine...");

    // Terminate here services:
    // ...

    closeLogFile("Engine terminated.");
}
