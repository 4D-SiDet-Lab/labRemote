#include <getopt.h>
#include <pwd.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

#include <iostream>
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

  std::vector<std::string> PSlist = EquipRegistry::listPowerSupply();
 
  EquipConf hw;

  std::shared_ptr<PowerSupplyChannel> PS;

  for (int i = 0; i < PSlist.size(); i++) {
    std::cout <<"Power supply class: " <<  PSlist.at(i) << " with models: ";
    const std::string name = PSlist.at(i);

    std::shared_ptr<IPowerSupply> ps = EquipRegistry::createPowerSupply(name, name);

    std::vector<std::string> models = ps->getListOfModels();
    if (models.empty()){
	std::cout << "No models listed for this PS" << std::endl;
    }
    else{
      for (int j = 0; j < models.size(); j++) {
	std::cout << models.at(j) << " ";
      }
      std::cout << std::endl;
    }
  }

  return 0;
}
