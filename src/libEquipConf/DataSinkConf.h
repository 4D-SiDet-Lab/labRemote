#ifndef DATASINKCONF__H
#define DATASINKCONF__H

#include <string>
#include <unordered_map>

#include <nlohmann/json.hpp>

#include "IDataSink.h"

using json = nlohmann::json;

/** Factory for discovering data sink resources and instantiate/configure them.
 * 
 * This class has Python bindings.
 *
 * Valid JSON config file contains the follow blocks:
 *  - datasink: type of measurement format (i.e. ConsoleSink)
 */
class DataSinkConf
{
public:
  /** Configuration @{ */
  
  /** Constructor */
  DataSinkConf();

  /** Constructor
   * @param hardwareConfigFile input JSON file with list of datasink resources and options
   */
  DataSinkConf(const std::string& hardwareConfigFile);

  /** Constructor
   * @param hardwareConfig JSON object with list of datasink sources and options
   */ 
  DataSinkConf(const json& hardwareConfig);

  ~DataSinkConf();

  /** Set input hardware list file
   * @param hardwareConfigFile input JSON file with list of datasink resources and options
   */
  void setHardwareConfig(const std::string& hardwareConfigFile);

  /** Set input hardware list file
   * @param hardwareConfig input JSON object with list of datasink resources and options
   */
  void setHardwareConfig(const json& hardwareConfig);

  /** Get device JSON configuration 
      @param label data sink name
      @return data sink JSON configuration (by reference)
   */  
  json getDataSinkConf(const std::string& label);
  
  /** @} */

public:
  /** Get (or create) data sink handles (by label) 
   * @{ 
   */

  /** Get DataSink object corresponding to name
   *
   * If this is the first time the data sink name is requested:
   *  1. Create the object
   *
   * @param name label for the datasink object in JSON configuration file
   */
  std::shared_ptr<IDataSink> getDataSink(const std::string& name);  

  /** @} */
  
private:

  /// JSON file with hardware list and options (see example input-hw.json file for syntax)
  json m_hardwareConfig;

  /// Stored handles of IDataSink pointers created
  std::unordered_map<std::string, std::shared_ptr<IDataSink>> m_listDataSink;

};

#endif
