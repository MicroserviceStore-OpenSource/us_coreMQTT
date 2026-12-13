# coreMQTT Microservice

An embedded Microservice that wraps the **FreeRTOS coreMQTT** client library and
exposes it as an independent, run-time isolated, access-controlled executable
for Microcontrollers (Arm Cortex-M / RISC-V) running under the embedded
Microservice Runtime (eMR).

## Overview

This Microservice provides a lightweight, session-based MQTT client. It receives
requests over IPC, parses them, calls the coreMQTT API, and responds back to the
caller. The TLS transport used underneath is provided by the eMR as a
**Universal Resource**.

### Credits & License (IMPORTANT)

> This Microservice is built on top of the open-source **coreMQTT** library.
>
> - **Owner / Account**: FreeRTOS (Amazon Web Services)
> - **Repository**: https://github.com/FreeRTOS/coreMQTT
> - **Pinned Commit**: `04845c6`
> - **License**: MIT License
> - **Website**: https://www.freertos.org/mqtt/index.html
>
> **All credit for the coreMQTT library goes to FreeRTOS / Amazon Web Services
> and its contributors.** This project only wraps their work into an embedded
> Microservice; it does not claim ownership of the coreMQTT source.

## How to Build and Run

### Prerequisites

- Clone the open-source library and initialise the repository with `make init_repo`. It clones coreMQTT (see `Libs/libraries.txt`). It also clones mbedtls so the simulator can stand in for the TLS Universal Resource.
- Copy the required CPU Core SDK from the Microservice Store to `Environment/CPU/`.
- Generate a config file under `Configurations\`.
- Connect takes three certificate handles, `uint32_t`, in this order: Root, Device, PrivateKey.
  - The certificates are saved on the device as Root Params, as part of the Provisioning Data.
  - In the Microservice Store Product Dashboard or the Microservice Store VSCode Extension, the developer sets these certificates.
  - The Factory package (`Configurations\FactoryPackage\`) or the Provisioning package (`Configurations\Provisioning\`) has `VendorRPCustomTags.h`, which lists the Root Param IDs (the certificate IDs).
  - The certificates are assigned to the Microservice as Assigned Root Params in the Microservice Metadata. Otherwise the Runtime does not grant access.
  - The test application includes `VendorRPCustomTags.h` and passes those IDs to the Microservice API.
  - Simulator test (`make CONFIG=sim simulator`). Create a certificate for `broker.hivemq.com` and save the files in the working directory of that command. Do not commit these files.
    - Root certificate: `8020FFFF`. Download `https://www.amazontrust.com/repository/AmazonRootCA1.pem` and save it under that name. This broker does not ask for a client certificate. The root CA is the one it checks.
    - Device certificate: `8021FFFF`
    - Private key: `8022FFFF`

Create a Microservice Store package with `make package CONFIG=<CONFIG_NAME>`.

## Running Test Simulator
You dont need and embedded target to run the tests. There is a simulator config where you can run the Microservice and a Test Application in the development environment (Linux). Test Application tries to connect to `broker.hivemq.com` port 8883 using the Microservice.

   ```
        host        = "broker.hivemq.com";
        clientId    = "usCoreMqttSmokeTest";
        topic       = "us/coreMQTT/test";
        payload     = "hello-from-microservice";
        port        = 8883;
   ```

### Run The Simulator
 > make simulator CONFIG=sim

You should see the test results

```
$ make simulator CONFIG=sim

Running simulator (timeout 1s)...
========================================

   0 > coreMQTT Microservice. Version : 1.0
   1 > Container : Microservice Test User App
   1 > Test Connect    : expected 0, actual 0 -> SUCCESS
   1 > Test Subscribe  : expected 0, actual 0 -> SUCCESS
   1 > Test Publish    : expected 0, actual 0 -> SUCCESS
   1 > Test ProcessLoop: expected 0, actual 0 -> SUCCESS
   1 > Test Disconnect : expected 0, actual 0 -> SUCCESS
   1 > Test NoSession  : expected 4, actual 4 -> SUCCESS
   1 > usTest : SUCCESS

========================================
Simulator run complete.

```

### Configurations
Please see `Configurations/sim.config` for the configurations.
