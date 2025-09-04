#include "adc.h"
#include <open62541.h>
#include <signal.h>
#include <thread>
#include <chrono>
#include <iostream>

static volatile UA_Boolean running = UA_TRUE;

static void stopHandler(int sig)
{
    running = UA_FALSE;
}

static ADC adc; // Global ADC instance (wrapper)

static UA_StatusCode setConfigCallback(
    UA_Server *server,
    const UA_NodeId *sessionId, void *sessionHandle,
    const UA_NodeId *methodId, void *methodHandle,
    const UA_NodeId *objectId, void *objectHandle,
    size_t inputSize, const UA_Variant *input,
    size_t outputSize, UA_Variant *output)
{

    if (inputSize != 3)
    {
        return UA_STATUSCODE_BADINVALIDARGUMENT;
    }

    UA_Int32 sampleRate = *(UA_Int32 *)input[0].data;
    UA_Int32 amplitude = *(UA_Int32 *)input[1].data;
    UA_Double frequency = *(UA_Double *)input[2].data;

    try
    {
        ADC::Config config(sampleRate, amplitude, frequency);
        adc.initialize(config);
        adc.start();
        std::this_thread::sleep_for(std::chrono::seconds(5));
        adc.stop();
    }
    catch (const std::exception &e)
    {
        std::cerr << "[Server] Simulation error: " << e.what() << std::endl;
        return UA_STATUSCODE_BADINTERNALERROR;
    }

    return UA_STATUSCODE_GOOD;
}

int main(void)
{
    signal(SIGINT, stopHandler);
    signal(SIGTERM, stopHandler);

    // Create OPC-UA server
    UA_Server *server = UA_Server_new();
    UA_ServerConfig_setDefault(UA_Server_getConfig(server));

    // Define method attributes
    UA_MethodAttributes attr = UA_MethodAttributes_default;
    attr.description = UA_LOCALIZEDTEXT_ALLOC("en-US", "Set ADC Config and Start Simulation");
    attr.displayName = UA_LOCALIZEDTEXT_ALLOC("en-US", "setConfig");
    attr.executable = UA_TRUE;
    attr.userExecutable = UA_TRUE;

    // Define input arguments
    UA_Argument inputArg[3];
    UA_Argument_init(&inputArg[0]);
    inputArg[0].name = UA_STRING_ALLOC("sampleRate");
    inputArg[0].dataType = UA_TYPES[UA_TYPES_INT32].typeId;
    inputArg[0].description = UA_LOCALIZEDTEXT_ALLOC("en-US", "Sample Rate (Hz)");
    inputArg[0].valueRank = UA_VALUERANK_SCALAR;

    UA_Argument_init(&inputArg[1]);
    inputArg[1].name = UA_STRING_ALLOC("amplitude");
    inputArg[1].dataType = UA_TYPES[UA_TYPES_INT32].typeId;
    inputArg[1].description = UA_LOCALIZEDTEXT_ALLOC("en-US", "Amplitude");
    inputArg[1].valueRank = UA_VALUERANK_SCALAR;

    UA_Argument_init(&inputArg[2]);
    inputArg[2].name = UA_STRING_ALLOC("frequency");
    inputArg[2].dataType = UA_TYPES[UA_TYPES_DOUBLE].typeId;
    inputArg[2].description = UA_LOCALIZEDTEXT_ALLOC("en-US", "Frequency (Hz)");
    inputArg[2].valueRank = UA_VALUERANK_SCALAR;

    // Add method node to server
    UA_NodeId methodId;
    UA_StatusCode retval = UA_Server_addMethodNode(
        server,
        UA_NODEID_NUMERIC(1, 62541),
        UA_NODEID_NUMERIC(0, UA_NS0ID_OBJECTSFOLDER),
        UA_NODEID_NUMERIC(0, UA_NS0ID_HASCOMPONENT),
        UA_QUALIFIEDNAME_ALLOC(1, "setConfig"),
        attr,
        &setConfigCallback,
        // NULL, // nodeContext
        3, inputArg,
        0, NULL, // outputArguments
        // NULL,    // userContext
        NULL, // nodeContext
        &methodId);

    // Clean up allocated strings
    UA_MethodAttributes_clear(&attr);
    UA_Argument_clear(&inputArg[0]);
    UA_Argument_clear(&inputArg[1]);
    UA_Argument_clear(&inputArg[2]);

    if (retval != UA_STATUSCODE_GOOD)
    {
        std::cerr << "[Server] Failed to add method node: " << UA_StatusCode_name(retval) << std::endl;
        UA_Server_delete(server);
        return EXIT_FAILURE;
    }

    // Run server
    std::cout << "[Server] Starting OPC-UA server at opc.tcp://localhost:4840\n";
    retval = UA_Server_run(server, &running);

    // Cleanup
    UA_Server_delete(server);
    return retval == UA_STATUSCODE_GOOD ? EXIT_SUCCESS : EXIT_FAILURE;
}