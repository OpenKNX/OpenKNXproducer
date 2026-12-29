
# OpenKNXproducer

**OpenKNXproducer** is a  commandline tool to create knxprod files for ETS.

It is the successor of [multiply-channels](https://github.com/mumpf/multiply-channels), which will be discontinued. multiply-channels and OpenKNXproducer are compatible, as long as you want to convert simple xml-sources using ETS 5.x. As soon as you use the include-functionality of these tools, there is no compatibility anymore.

For [OpenKNX_Projects](https://github.com/OpenKNX) or for knxprod-creation with ETS 6 you should use OpenKNXproducer.


## Contents

* [Usage](#usage)
  * [Features and Arguments](#features-and-arguments)
  * [Examples](#examples)
  * [Hardware configuration](#hardware-configuration)
  * [Tipps](#tipps)
* [Installation](#installation)
  * [Requirements](#requirements)


## Usage

### Features and Arguments

The current version provides the following verbs: 
- **create**     Check given xml file and create knxprod
- **check**      Execute sanity checks on given xml file
- **knxprod**    Create knxprod file from given xml file without checks
- **new**        Create new xml file with a fully commented and working mini exaple
- **help**       Display more information on a specific command.
- **version**    Display version information.

This tool also creates a header file with defines for all parameter and communication object definitions in the XML.


### Examples

- ``OpenKNXproducer new --ProductName=TempSensor --AppNumber=567 Sensor``

  Creates initial Sensor.xml, do sanity checks produce Sensor.h, produce Sensor.knxprod

- ``OpenKNXproducer create Sensor``

  Reads Sensor.xml, do sanity checks, produce Sensor.h, produce Sensor.knxprod

- ``OpenKNXproducer knxprod -o device.knxpord Sensor.xml``

  Reads Sensor.xml, produce device.knxprod

- ``OpenKNXproducer check Sensor.xml``

  Reads Sensor.xml, do sanity checks


### Hardware configuration

An application may support several devices, which differ in the number of channels or in the available modules. The file `<OAM>.build.json` next to the main XML describes all these devices and their values. There is one file for all build kinds: `Shelly.build.json` belongs to `Shelly.xml` and `Shelly-Release.xml`. Without this file nothing changes in the result. Its format is described by `build.schema.json` and `Hardwarekonfiguration.md` in OGM-Common.

The build kind is derived from the name of the main XML: `Shelly.xml` is `Beta`, otherwise it is the part after the name of the OAM, so `Shelly-Release.xml` is `Release` and `Shelly-Dev.xml` is `Dev`. The hardware page contains the devices without `onlyFor` and those whose `onlyFor` contains this build kind. `create` prints the result:

```
- Hardware configuration...
  Hardware page for build kind 'Dev': 1 of 3 devices
```

If a device is missing in ETS, compare its `onlyFor` with this build kind. `hwConfig` is just checked for the devices of the current build kind.

```json
"hwConfig": {
  "SWA_VisibleChannels": 2,
  "SWA_HardwareVariantCanMeasure": true,
  "BASE_ModuleEnabled_SHC": false
}
```

Each run of `create` writes `<OAM>.build.proposal.json` next to it, also if there are errors. It contains the build JSON, completed by all parameters marked with `op:hardwareDefault` and their defaults. Parameters which do not exist any more are moved to `removed`, but not those of modules which are not part of the application. Devices for other build kinds stay unchanged. The developer takes over the changes by hand, the producer never changes `<OAM>.build.json`. Without a build JSON the proposal contains a sample entry, it is just written for documents whose `op:minOpenKNXproducerVersion` is at least 4.6.0. The proposal does not belong into the repository, add this line to `.gitignore`:

```
**/*.build.proposal.json
```

`hwConfig` contains parameters with their final names, for channels names like `SWA_f1Something`. If a parameter has more than one `ParameterRef`, the name needs the suffix `:n` with the last two digits of the `Id` of the `ParameterRef`, e.g. `MOD_Name:2`.

| Type | Value |
|---|---|
| `TypeNumber`, `TypeTime`, `TypeRestriction` | integer number, for parameters with 1 bit also `true` and `false` |
| `TypeFloat` | number |
| `TypeColor` | `"#RRGGBB"` |
| `TypeText`, `TypeIPAddress`, `TypeDate` | text |

Following attributes are used in the XML files of modules, the producer removes them from the result:

| Attribute | Meaning |
|---|---|
| `op:hardwareDefault="true"` | At a `Parameter`: its value depends on the hardware. At the `Channel` of a module: the availability of the module depends on the hardware |
| `op:hardwareConfig="true"` | The element is just used with a build JSON, otherwise it is removed |
| `op:hardwarePart` | `image`, `text1`, `text2` or `url`: the element is just used for devices with this information |

Wrong values are errors, additionally there are the following warnings. They can be suppressed with `op:nowarn` for all devices or with `nowarn` in the build JSON for one device. A warning about a parameter or module used by several devices appears just once, with `nowarn` it disappears if all of them suppress it.

| Warning | Meaning |
|---|---|
| 15 | The device is not part of the device registry OGM-HardwareConfig |
| 16 | A parameter in `hwConfig` is not marked with `op:hardwareDefault`. Ask the module developer to mark it or suppress the warning |
| 17 | The module of a parameter in `hwConfig` is not part of the application or its prefix is misspelled, its values are ignored |
| 18 | The image is wider than 500 pixels |
| 19 | No device is meant for the current build kind, the hardware page just contains "Alles". It can just be suppressed with `op:nowarn` |


### Tipps

If all sanity checks were OK and the knxprod file was created, there might be still problems using this file in ETS. Because the user is editing an xml file, there might be many other problems there, which are not checked by this tool yet.

**As a general hint:**
- if there is a problem importing the knxprod file into the product catalog (import function in ETS), there is usually a problem with Parameters-, ParameterTypes-, ComObjects-Section or the document structure itself.
- if import was successful, but you cannot add the device to your project, usually there is a problem in Dynamic-, ParameterRef-, ComObjectRef-Section.

Names of baggage files (`TargetPath` and `Name`) may just contain `A-Z`, `a-z`, `0-9`, underscore, dot and blank. In addition, the first difference of two names must not be an underscore against a dot or a directory (e.g. `Help.zip` and `Help_x.zip` or `Hardware/` and `Hardware_x.png`). ETS sorts such files differently and refuses the knxprod file with "no valid signature", so this is an error in the sanity checks.

If you find a situation, which is not yet checked but leads to errors in ETS, report a issue and I will add a new check or just create a pull request. Thank you. 

##


## Installation

### Requirements:

* This release is compatible with **Linux**, **macOS**, and **Windows 10/11** (x86, x64, Arm).

* ETS must be installed. Supported versions are: ETS 4, ETS 5.5, ETS 5.6, ETS 5.7, ETS 6.0 and ETS 6.3. The correct ETS converter version is automatically found dependent on xmlns of provided xml document. 
This project uses **.NET 6.0**.

### 1. Download and Extract the ZIP file

[Download the latest release](https://github.com/OpenKNX/OpenKNXproducer/releases) and extract the entire contents of the ZIP file into a directory.

### 2. Run the installation script

#### **Windows**

- Right-click on `Install-OpenKNX-Tools.ps1` → **Run with PowerShell**.
  Confirm any security warnings by selecting **Open File**.
- The tools will be copied to the target directories automatically. Progress will be displayed in the console.
- **Installation Hints**: **Windows: Script Execution Policy**
  - If you see "not digitally signed" error: **Solution - then try this:**
  - ```PowerShell.exe -ExecutionPolicy Bypass -File .\Install-OpenKNX-Tools.ps1```

#### macOS / Linux

- Ensure **PowerShell (pwsh)** is installed: [PowerShell GitHub Releases](https://github.com/PowerShell/powershell/releases)
- ```pwsh ./Install-OpenKNX-Tools.ps1```
- **Installation Hints**:
  - **macOS**: Security Block on First Launch* When starting OpenKNXproducer for the first time, macOS may block the app (unidentified developer). Try to start the app → macOS shows a warning. 
  - **Solution:**
    - Go to System Settings → Security & Privacy → General → Click Allow Anyway
    - Start the app again.

### 3. Remove / Uninstallation

- Use Remove-OpenKNX-Tools.ps1 following similar steps.
- ```pwsh ./Remove-OpenKNX-Tools.ps1```



