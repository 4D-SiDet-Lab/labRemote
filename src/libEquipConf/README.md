# Equipment configuration
This library provides support for dynamic usage of hardware of the same type without the need of recompiling the program when a different model of the same hardware is used.

## Configuration

The hardware configuration is stored in JSON file.
An example of input JSON file is provided in the libEquipConf folder.

The main top-fields of the JSON configuration are:
- version: to ensure compatibility of configuration file with labRemote software version;
- options: version-specific general options (e.g. autoconfiguration of some hardware parameters, if supported);
- hardware: this is the main part, containing a list of hardware to be used in the program. Each hardware has a unique names and a set of attributes that are hardware-dependent.

### Hardware section
List of devices for which to set names and needed parameters.
An example of hardware configuration follows just for illustration.
Each hardware must have a name and can have the following properties (required ones marked with *)
  - *hw-type: type of hardware device; the supported ones are:
     - "PS": power-supply
  - *hw-model: model for the particular hardware (name of dedicated class)
  uuid: universal ID of hardware, to ensure unique association
  communication: details of communication, can be hardware-specific but generally can include:
     - comm-protocol: communication protocol name
     - comm-port: communication port/address
  custom fields that depend on specific hardware can then be present and used as needed.
  examples include:
  PS:
     - channels: assigns names to easily map physical channels to logical ones.

