#include "PowerSupplyChannel.h"

#include "Logger.h"

PowerSupplyChannel::PowerSupplyChannel(const std::string& name, std::shared_ptr<IPowerSupply> ps, unsigned channel)
  : m_name(name), m_ps(ps), m_channel(channel)
{ }

std::string PowerSupplyChannel::getName() const
{ return m_name; }

std::shared_ptr<IPowerSupply> PowerSupplyChannel::getPowerSupply() const
{ return m_ps; }

unsigned PowerSupplyChannel::getChannel() const
{ return m_channel; }

void PowerSupplyChannel::setProgram(const nlohmann::json& settings)
{ m_program=settings; }

void PowerSupplyChannel::program()
{
  for (const auto &cmd : m_program.items())
    {
      if (cmd.key()=="maxvoltage")
	{
	  setVoltageProtect(cmd.value());
	}
      else if (cmd.key()=="maxcurrent")
	{
	  setCurrentProtect(cmd.value());
	}
      else if (cmd.key()=="voltage")
	{
	  setVoltage(cmd.value());
	}
      else if (cmd.key()=="current")
	{
	  setCurrent(cmd.value());
	}
      else
	{
	  logger(logWARNING) << "Unknow program option "<<cmd.key()<<" " <<cmd.value();
	}	     
    }
}


  
void PowerSupplyChannel::turnOn()
{ m_ps->turnOn(m_channel); }

void PowerSupplyChannel::turnOff()
{ m_ps->turnOff(m_channel); }

void PowerSupplyChannel::setCurrent(double cur)
{ m_ps->setCurrent(cur, m_channel); }  

void PowerSupplyChannel::setCurrentProtect(double cur)
{ m_ps->setCurrentProtect(cur, m_channel); }

double PowerSupplyChannel::getCurrent()
{ return m_ps->getCurrent(m_channel); }
 
void PowerSupplyChannel::setVoltage(double volt)
{ m_ps->setVoltage(volt, m_channel); }

void PowerSupplyChannel::setVoltageProtect(double volt)
{ m_ps->setVoltageProtect(volt, m_channel); }

double PowerSupplyChannel::getVoltage()
{ return m_ps->getVoltage(m_channel); }
