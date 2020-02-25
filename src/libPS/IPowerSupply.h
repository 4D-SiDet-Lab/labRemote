#ifndef GENERICPS_H
#define GENERICPS_H

#include <string>
#include <nlohmann/json.hpp>

/** Generic power supply interface. 

    Functions that should be optional but expected to be generic enough
    to end up in this class should not be virtual pure and instead should
    have a dummy implementation in Generic.cpp throwing an error that such
    functionality is not implemented.
    The hardware configuration is given via a json object and can be harware
    specific. 
    A typical workflow would be:
      IPowerSupply *ps;
      ps->configure(specificPSConfigJSON);
      ps->connect();
      ps->initialize();
      ps->setVoltage(1.2, 1);
      ps->turnOn();
      //....
      ps->turnOff();
    More commonly the power supply will be retrieved from the equipment registry, 
    which will take care of its configuration already, e.g.:
      EquipConf hw(completeConfigJSON);
      td::shared_ptr<IPowerSupply> PS = hw.getPowerSupply("PS");
      ps->connect(); 
      ps->initialize(); 
      ps->setVoltage(1.2, 1);
      ps->turnOn(); 
      //....
      ps->turnOff();
 */
class IPowerSupply {
 public:

  /** Constructor. 
   * Note: do NOT do any active command in the constructor. Only initialize local variables.
   */
  IPowerSupply(std::string name);

  /** Store JSON hardware configuration 
   * @param config JSON configuration for the given power supply only
   */
  virtual bool configure(nlohmann::json config);

  /** Retrieve hardware configuration 
      @return hardware JSON configuration
   */
  nlohmann::json getConfiguration();
  
  /** Connect to device and update configuration.
   * @param configuration stored as JSON. 
   */
  virtual bool connect(nlohmann::json config);

  /** Connect to device using existing configuration. */
  virtual bool connect() = 0;
  
  /** Execute any device initialization [optional] */
  virtual bool initialize();

  /** Turn on power supply. 
   * @param channel channel, if any
   */  
  virtual bool turnOn(unsigned channel = 0) = 0;

  /** Turn off power supply 
   * @param channel channel, if any
   */
  virtual bool turnOff(unsigned channel = 0) = 0;

  /** Set current of PS
      @param cur current [A]
      @param channel channel (if any)
   */
  virtual bool setCurrent(double cur, int channel = 0) = 0;

  /** Set current protection [optional]
   * @param cur maximum current [A]
   * @param channel channel (if any)
   */
  virtual bool setCurrentProtect(double cur, int channel = 0);

  /** Get current of PS
   * @param channel channel (if any)
   * @return current as string ([A] or as specified)
   */
  virtual std::string getCurrentStr(int channel = 0) = 0;

  /** Get current of PS
   * @param channel channel (if any)
   * @return current, convert to [A]
   */
  virtual float getCurrent(int channel = 0);
  
  /** Set voltage of PS       
   * @param volt voltage [V]
   * @param channel channel (if any)
   */
  virtual bool setVoltage(double volt, int channel = 0) = 0;

  /** Set current protection [optional]
   * @param volt maximum current [A]
   * @param channel channel (if any)
   */
  virtual bool setVoltageProtect(double volt, int channel = 0);  

  /** Get voltage of PS.
   * @param channel channel (if any)
   * @return voltage as string ([V] or as specified)
   */
  virtual std::string getVoltageStr(int channel = 0) = 0;

  /** Get voltage of PS.
   * @param channel channel (if any)
   * @return voltage, convert to [V]
   */
  virtual float getVoltage(int channel = 0);

 protected:

  /** Store device configuration. */
  nlohmann::json m_config;

  /** Store device configuration name */
  std::string m_name;
  
};

#endif
