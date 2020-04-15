#ifndef BK16XXPS_H
#define BK16XXPS_H

#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <termios.h>      

#include "IPowerSupply.h"

#include "SerialCom.h"

	class Bk16XXPs : public IPowerSupply
	{
	public:
		Bk16XXPs(const std::string& name);
		~Bk16XXPs();

		virtual void connect();	

		virtual void reset();

		/* This power supply does not have 
		 * a functionality that gives
		 * the model of the PS connected
		 * returns an empty string
		 */
		virtual std::string identify();

		virtual void turnOn(unsigned channel);
		virtual void turnOff(unsigned channel);

		virtual double getCurrent(unsigned channel = 0);
		virtual double getVoltage(unsigned channel = 0);

		virtual void setCurrent(double cur, unsigned channel = 0);        
		virtual void setVoltage(double volt, unsigned channel = 0);        

		virtual void setVoltageProtect(double maxvolt , unsigned channel );
		virtual void setCurrentProtect(double maxcur  , unsigned channel );

		
		//Should probably add these to the IPowerSupply interface

		/** get voltage setting  */		
		double   getVoltageSetting();
		/** get voltage limit  */		
		double   getVoltageProtect();

		/** get current setting  */		
		double   getCurrentSetting();
		/** get current limit  */		
		double   getCurrentProtect();
		

	public:
		void connect_usb(const std::string& dev, const speed_t& baud);
        
	private:        
		std::unique_ptr<SerialCom> m_com=nullptr;
		
		void send(const std::string& cmd);
		std::string receive(const std::string& cmd);
		
		std::chrono::milliseconds m_wait{200};
	};

#endif
