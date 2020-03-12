#include "IPowerSupply.h"

#include <iostream>
#include <stdexcept>
#include "Logger.h"

IPowerSupply::IPowerSupply(const std::string& name)
{
  m_name = name;
}

void IPowerSupply::setConfiguration(const nlohmann::json& config)
{  
  m_config = config;
}

const nlohmann::json& IPowerSupply::getConfiguration() const
{
  return m_config;
}

void IPowerSupply::connect(const nlohmann::json& config)
{  
  setConfiguration(config); 
  return connect();
}

void IPowerSupply::program()
{
  if (m_config.contains("program"))
    {
    
      if (!m_config.contains("channels"))
	{
	  logger(logERROR) << "No channel defined for hardware " << m_name;
	  throw std::runtime_error("No channel defined for hardware " + m_name);
	}

      for (nlohmann::json::iterator channel= m_config["program"].begin(); channel!= m_config["program"].end(); ++channel)
	{
	  for (nlohmann::json::iterator el=m_config["program"][channel.key()].begin(); el!= m_config["program"][channel.key()].end(); ++el)
	    {
	      if (el.key()=="maxvoltage")
		{
		  setVoltageProtect(el.value(),m_config["channels"][channel.key()]);
		}
	      else if (el.key()=="maxcurrent")
		{
		  setCurrentProtect(el.value(),m_config["channels"][channel.key()]);
		}
	      else if (el.key()=="voltage")
		{
		  setVoltage(el.value(),m_config["channels"][channel.key()]);
		}
	      else if (el.key()=="current")
		{
		  setCurrent(el.value(),m_config["channels"][channel.key()]);
		}
	      else
		{
		  logger(logWARNING) << "Unknow program option "<<el.key()<<" " <<el.value();
		}	     
	    }
	}  
    }
  else
    {
      logger(logWARNING) << "No programs block in configuration JSON";
    }
}

void IPowerSupply::checkCompatibilityList()
{
  logger(logWARNING) << "checkCompatibiltyList() not implemented for this PS.";
}

void IPowerSupply::setCurrentProtect(double cur, unsigned channel)
{
  logger(logWARNING) << "setCurrentProtect() not implemented for this PS.";
}

void IPowerSupply::setVoltageProtect(double volt, unsigned channel)
{
  logger(logWARNING) << "setVoltageProtect() not implemented for this PS.";
}
