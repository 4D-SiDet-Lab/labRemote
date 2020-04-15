#ifndef IPOWERSUPPLY_H
#define IPOWERSUPPLY_H

#include <string>
#include <nlohmann/json.hpp>

/** Generic power supply interface. 

    Functions that should be optional but expected to be generic enough
    to end up in this class should not be virtual pure and instead should
    have a dummy implementation in IPowerSupply.cpp throwing an error that such
    functionality is not implemented.

    The hardware configuration is given via a json object and can be harware
    specific. 
    A typical workflow would be:
      IPowerSupply *ps;
      ps->setConfiguration(specificPSConfigJSON);
      ps->connect();
      ps->checkCompatibilityList();
      ps->turnOn();
      ps->setVoltage(1.2, 1); //to change the voltage      
      //....
      ps->turnOff();

    More commonly the power supply will be retrieved from the equipment registry, 
    which will take care of its configuration and connection already, e.g.:
      EquipConf hw(completeConfigJSON);
      td::shared_ptr<IPowerSupply> PS = hw.getPowerSupply("PS");
      ps->turnOn();       
      ps->setVoltage(1.2, 1); //to change the voltage
      //....
      ps->turnOff();
 */
class IPowerSupply
{
public:
  /** Constructor. 
   * Note: do NOT do any active command in the constructor. Only initialize local variables.
   * @param name Name of the power supply
   * @param models List of tested models (empty means no check is performed)
   */
  IPowerSupply(const std::string& name, std::vector<std::string> models={});

  /** Store JSON hardware configuration 
   * @param config JSON configuration for the given power supply only
   */
  virtual void setConfiguration(const nlohmann::json& config);

  /** Retrieve hardware configuration 
      @return hardware JSON configuration
  */
  const nlohmann::json& getConfiguration() const;

  /** Connect to device 
   * @param configuration stored as JSON. 
   */
  virtual void connect(const nlohmann::json& config);

  /** Connect to device using existing configuration. */
  virtual void connect() = 0;

  /** Execute reset of the device  */
  virtual void reset() = 0 ;

  /*
   * Check that the device model is supported by checking that 
   * the model identifier of the connected power supply is found
   * within a list of supported models for that power supply
   * Throws exception if compatibility is not found
   * If the list of model identifiers is empty, no check is performed
   */
  virtual void checkCompatibilityList();

  /** Return list of supported models. **/
  virtual std::vector<std::string> getListOfModels();

  /** Returns the model of the power supply connected. 
   * Throws an error if the PS class does not have this function implemented
   * PS classes should return an empty string if this functionality does not exist
   **/
  virtual std::string identify() = 0;

  /** Turn on power supply. 
   * @param channel channel, if any
   */
  virtual void turnOn(unsigned channel = 0) = 0;

  /** Turn off power supply 
   * @param channel channel, if any
   */
  virtual void turnOff(unsigned channel = 0) = 0;

  /** Set current of PS
      @param cur current [A]
      @param channel channel (if any)
   */
  virtual void setCurrent(double cur, unsigned channel = 0) = 0;

  /** Set current protection [optional]
   * @param cur maximum current [A]
   * @param channel channel (if any)
   */
  virtual void setCurrentProtect(double cur, unsigned channel = 0);

  /** Get current of PS
   * @param channel channel (if any)
   * @return current, convert to [A]
   */
  virtual double getCurrent(unsigned channel = 0) = 0;
 
  /** Set voltage of PS       
   * @param volt voltage [V]
   * @param channel channel (if any)
   */
  virtual void setVoltage(double volt, unsigned channel = 0) = 0;

  /** Set current protection [optional]
   * @param volt maximum current [A]
   * @param channel channel (if any)
   */
  virtual void setVoltageProtect(double volt, unsigned channel = 0);  

  /** Get voltage of PS.
   * @param channel channel (if any)
   * @return voltage, convert to [V]
   */
  virtual double getVoltage(unsigned channel = 0) = 0;

 protected:

  /** Store device configuration. */
  nlohmann::json m_config;

  /** Store device configuration name */
  std::string m_name;

  std::vector<std::string> m_models;

};

#endif
