#include <open62541.h>
#include <iostream>

int main()
{
    // Create OPC-UA client
    UA_Client *client = UA_Client_new();
    UA_ClientConfig_setDefault(UA_Client_getConfig(client));

    // Connect to server
    std::cout << "[Client] Connecting to opc.tcp://localhost:4840\n";
    UA_StatusCode retval = UA_Client_connect(client, "opc.tcp://localhost:4840");
    if (retval != UA_STATUSCODE_GOOD)
    {
        std::cerr << "[Client] Failed to connect: " << UA_StatusCode_name(retval) << std::endl;
        UA_Client_delete(client);
        return EXIT_FAILURE;
    }

    // Get user input for configuration
    UA_Int32 sampleRate;
    UA_Int32 amplitude;
    UA_Double frequency;

    std::cout << "Enter sample rate (Hz, positive integer): ";
    std::cin >> sampleRate;
    if (std::cin.fail() || sampleRate <= 0)
    {
        std::cerr << "[Client] Invalid sample rate. Must be a positive integer." << std::endl;
        UA_Client_disconnect(client);
        UA_Client_delete(client);
        return EXIT_FAILURE;
    }

    std::cout << "Enter amplitude (non-negative integer): ";
    std::cin >> amplitude;
    if (std::cin.fail() || amplitude < 0)
    {
        std::cerr << "[Client] Invalid amplitude. Must be non-negative." << std::endl;
        UA_Client_disconnect(client);
        UA_Client_delete(client);
        return EXIT_FAILURE;
    }

    std::cout << "Enter frequency (Hz, non-negative double): ";
    std::cin >> frequency;
    if (std::cin.fail() || frequency < 0.0)
    {
        std::cerr << "[Client] Invalid frequency. Must be non-negative." << std::endl;
        UA_Client_disconnect(client);
        UA_Client_delete(client);
        return EXIT_FAILURE;
    }

    // Prepare input arguments for setConfig method
    UA_Variant input[3];
    UA_Variant_init(&input[0]);
    UA_Variant_setScalar(&input[0], &sampleRate, &UA_TYPES[UA_TYPES_INT32]);

    UA_Variant_init(&input[1]);
    UA_Variant_setScalar(&input[1], &amplitude, &UA_TYPES[UA_TYPES_INT32]);

    UA_Variant_init(&input[2]);
    UA_Variant_setScalar(&input[2], &frequency, &UA_TYPES[UA_TYPES_DOUBLE]);

    // Call setConfig method on server
    std::cout << "[Client] Calling setConfig with sampleRate=" << sampleRate
              << ", amplitude=" << amplitude
              << ", frequency=" << frequency << "\n";
    size_t outputSize;
    UA_Variant *output;
    retval = UA_Client_call(
        client,
        UA_NODEID_NUMERIC(0, UA_NS0ID_OBJECTSFOLDER),
        UA_NODEID_NUMERIC(1, 62541),
        3, input,
        &outputSize, &output);

    if (retval == UA_STATUSCODE_GOOD)
    {
        std::cout << "[Client] Method call successful. Simulation running on server.\n";
    }
    else
    {
        std::cerr << "[Client] Method call failed: " << UA_StatusCode_name(retval) << std::endl;
    }

    // Cleanup
    UA_Array_delete(output, outputSize, &UA_TYPES[UA_TYPES_VARIANT]);
    UA_Client_disconnect(client);
    UA_Client_delete(client);
    return retval == UA_STATUSCODE_GOOD ? EXIT_SUCCESS : EXIT_FAILURE;
}