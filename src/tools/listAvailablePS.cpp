#include <getopt.h>
#include <pwd.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>

#include "Logger.h"
#include "RigolDP832.h"
#include "EquipConf.h"
#include "IPowerSupply.h"
#include "PowerSupplyRegistry.h"
#include "AgilentPs.h"

#include <nlohmann/json.hpp>
using json = nlohmann::json;

int main(int argc, char*argv[])
{
  int channel = 1;

  // get list of registered classes
  std::vector<std::string> PSlist = EquipRegistry::listPowerSupply();

  EquipConf hw;

  std::shared_ptr<PowerSupplyChannel> PS;
  
  int classLength = 20;
  int modelLength = 40;
  std::cout << "| Class" << std::setfill(' ') << std::setw(classLength-6) <<"|" << " Models"<< std::setw(modelLength-7) << "|"<<std::endl;
  std::cout << "|" << std::setfill('-') << std::setw(classLength) << "|" <<std::setfill('-') << std::setw(modelLength) <<"|"<<std::endl;

  int l;

  for (int i = 0; i < PSlist.size(); i++) {
    l = 0; 

    std::cout << "| " << PSlist.at(i) << std::setfill(' ') << std::setw(classLength-PSlist.at(i).size()-1)<<  "|";
    const std::string name = PSlist.at(i);

    // create instance of IPowerSupply   
    std::shared_ptr<IPowerSupply> ps = EquipRegistry::createPowerSupply(name, name);

    // get list of models   
    std::vector<std::string> models = ps->getListOfModels();
    
    if (models.empty()){
      std::cout << " N.A" << std::setfill(' ') << std::setw(modelLength-4)<<  "|" << std::endl;
    }
    else{
      for (int j = 0; j < models.size(); j++) {
	std::cout << " " <<  models.at(j);
	l = l + models.at(j).size()+1;
      }
      std::cout << std::setfill(' ') << std::setw(modelLength-l) << "|" << std::endl;
     }
  }

  return 0;
}
