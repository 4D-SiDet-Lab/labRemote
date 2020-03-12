#ifndef EQUIPCONF__H
#define EQUIPCONF__H

#include <string>
#include <unordered_map>

#include <nlohmann/json.hpp>

#include "IPowerSupply.h"

using json = nlohmann::json;

/** Factory for discovering hardware resources and instantiate/configure controllers. */
class EquipConf {
 public:
  /** Configuration @{ */
  
  /** Constructor */
  EquipConf();

  /** Constructor
   * @param hardwareConfigFile input JSON file with list of hardware resrouces and options
   */
  EquipConf(const std::string& hardwareConfigFile);

  /** Constructor
   * @param hardwareConfig JSON object with list of hardware sources and options
   */ 
  EquipConf(json hardwareConfig);

  ~EquipConf();

  /** Set input hardware list file
   * @param hardwareConfigFile input JSON file with list of hardware resrouces and options
   */
  bool setHardwareConfig(const std::string& hardwareConfigFile);

  /** Set input hardware list file
   * @param hardwareConfig input JSON object with list of hardware resrouces and options
   */
  bool setHardwareConfig(json hardwareConfig);

  /** Get device JSON configuration 
      @param label device name
      @return device JSON configuration (by reference)
   */  
  json getDeviceConf(const std::string& label);

  /** Get specific device property
      @param label device name
      @param key configuration key
      @return property value (templated)
  */
  template <class T> T& getProperty(const std::string& label, const std::string& key);

  /** Get specific device property (const value) 
      @param label device name
      @param key configuration key
      @return property value (templated, const)
   */
  template <class T> const T getPropertyConst(const std::string& label, const std::string& key);
  
  /** @} */

 public:
  /** Get (or create) hardware handles (by label) 
   * @{ 
   */

  /** Get Power-Supply object; if it was not instantiated yet, create the object.
   * @param name label for the hardware object in JSON configuration file (*not* the model)
   */
  std::shared_ptr<IPowerSupply> getPowerSupply(const std::string& name);  

  /** @} */
  
 private:

  /// JSON file with hardware list and options (see example input-hw.json file for syntax)
  json m_hardwareConfig;

  /// Stored handles of power IPowerSupply pointers created
  std::unordered_map<std::string, std::shared_ptr<IPowerSupply>> m_listPowerSupply;

  /** Determine missing configuration of connected hardware, if possible.
      Can as well perform some minimal validation of the input.
      @return true if successful
   */
  bool autoConfigure();  

  /** Auto-configuration for Power Supplies
   * @param hw JSON hardware configuration for this device
   */
  bool autoConfigurePS(json device);
  
};

#endif
