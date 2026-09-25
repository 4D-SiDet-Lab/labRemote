#include <DataSinkConf.h>
#include <IDataSink.h>
#include <dirent.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <nlohmann/json-schema.hpp>
#include <sstream>
#include <thread>
#include <vector>

#include "CAENSY5527dev.h"
#include "Logger.h"
using nlohmann::json;
using nlohmann::json_schema::json_validator;
using json = nlohmann::json;

struct myFile {
    std::string name;
    time_t mtime;
};

std::string configFile = "config.json";
std::string streamName = "Powersupplies";

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout << "Please provide CAEN ip address and device file directory!"
                  << std::endl;
        return 1;
    }

    std::string ip_address = argv[1];
    std::string fileDir = argv[2];

    if (argc > 3) configFile = argv[3];
    if (argc > 4) streamName = argv[4];

    CAENSY5527dev ps;

    ps.setConfiguration(ip_address, "admin", "p3t4l1nUx");

    std::cout << "ModelName: " << ps.identify() << std::endl;

    std::vector<unsigned short> SerNumList = ps.getSerNumList();
    int NrOfSlot = SerNumList.size();

    int num_serial = 19889;
    bool isHV = false;
    int idx_slot = 0;

    for (int idx = 0; idx < NrOfSlot; idx++) {
        std::cout << "slot#" << idx << ", SerNum " << SerNumList[idx]
                  << std::endl;
    }

    DataSinkConf ds;
    ds.setHardwareConfig(configFile);
    std::shared_ptr<IDataSink> stream = ds.getDataStream(streamName);

    auto start_influx = std::chrono::high_resolution_clock::now();
    std::map<int, bool> caenMap;
    std::ifstream configFile_input(configFile);
    json configFile_json;
    configFile_input >> configFile_json;
    for (const auto& slot : configFile_json["caen_slots"]) {
        int serial = slot["serial"];
        bool isHV = slot["isHV"];
        // std::cout << "Serial: " << serial << ", isHV: " << isHV << std::endl;
        caenMap[serial] = isHV;
    }

    for (const auto& pair : caenMap) {
        std::cout << "To be saved to influx, Serial: " << pair.first
                  << ", isHV: " << pair.second << std::endl;
    }

    while (true) {
        // update channel status to grafana
        auto end_influx = std::chrono::high_resolution_clock::now();
        auto duration_influx = std::chrono::duration_cast<std::chrono::seconds>(
                                   end_influx - start_influx)
                                   .count();

        if (duration_influx > 30)  // do grafana update every 30 seconds
        {
            auto start_measure = std::chrono::high_resolution_clock::now();
            for (const auto& pair : caenMap) {
                int serial_influx = pair.first;
                bool isHV_influx = pair.second;
                int idx_slot_influx = -1;
                for (int idx = 0; idx < NrOfSlot; idx++) {
                    if (SerNumList[idx] == serial_influx) idx_slot_influx = idx;
                }
                if (idx_slot_influx == -1) continue;

                ps.setSlot(idx_slot_influx, isHV_influx);
                int nChannels = isHV_influx ? 12 : 8;
                for (int ich = 0; ich < nChannels; ich++) {
                    bool isOn_ = ps.isOn(ich);
                    double voltage_ = ps.measureVoltage(ich);
                    double current_ = ps.measureCurrent(ich);
                    if (isHV_influx) current_ = current_ * 1000000.0;  // uA
                    std::cout << "Serial: " << serial_influx
                              << ", isOn = " << isOn_
                              << ", voltage = " << voltage_
                              << ", current = " << current_ << std::endl;

                    stream->setTag("Channel",
                                   "serial_" + std::to_string(serial_influx) +
                                       "_CH" + std::to_string(ich));
                    stream->setTag("Sensor", "Module");
                    stream->startMeasurement("rack1_CAEN",
                                             std::chrono::system_clock::now());
                    stream->setField("Voltage", voltage_);
                    stream->setField("Current", current_);
                    stream->setField("isOn", isOn_);
                    stream->recordPoint();
                    stream->endMeasurement();
                }
            }

            start_influx = std::chrono::high_resolution_clock::now();
            auto end_measure = std::chrono::high_resolution_clock::now();
            auto duration_measure =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    end_measure - start_measure)
                    .count();
            std::cout << "Total time used for influx status update: "
                      << duration_measure << " ms" << std::endl;
        }

        // loop over all device files
        DIR* dirp = opendir(fileDir.c_str());
        struct dirent* dp;
        std::vector<myFile> devFiles;
        while ((dp = readdir(dirp)) != NULL) {
            struct stat filestat;
            stat(dp->d_name, &filestat);
            myFile file;

            file.name = dp->d_name;
            if (file.name.substr(0, 8) != "CAEN_dev") continue;
            if (file.name.find(ip_address) == std::string::npos) continue;
            file.mtime = filestat.st_mtime;
            devFiles.push_back(file);
        }
        closedir(dirp);

        if (devFiles.size() == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            continue;
        }

        std::sort(
            devFiles.begin(), devFiles.end(),
            [](const myFile& a, const myFile& b) { return a.mtime < b.mtime; });

        for (const auto& devFile_m : devFiles) {
            std::string devFile = devFile_m.name;
            std::string file_in_name = fileDir + "/" + devFile;
            // open the file
            std::cout << "check file: " << file_in_name << std::endl;
            std::ifstream file_in(file_in_name);
            std::string line_in = "";
            if (file_in.is_open()) {
                while (std::getline(file_in, line_in)) {
                    if (line_in.substr(line_in.size() - 4) == "===>") break;
                }
            }
            file_in.close();
            if (line_in == "") continue;
            std::cout << " Get command to process: " << line_in << std::endl;
            // split the line by space
            std::istringstream iss(line_in);
            std::vector<std::string> line_in_vec;
            for (std::string s; iss >> s;) line_in_vec.push_back(s);

            // for(int idx=0; idx<line_in_vec.size(); idx++)
            //{
            //    std::cout<<line_in_vec[idx]<<std::endl;
            //}

            // get the componenets of commands
            if (line_in_vec[0] != ip_address) continue;
            num_serial = std::stoi(line_in_vec[1]);
            for (int idx = 0; idx < NrOfSlot; idx++) {
                if (SerNumList[idx] == num_serial) idx_slot = idx;
            }
            isHV = (line_in_vec[4] == "true") ? true : false;

            std::size_t start_pos = line_in_vec[3].find_first_of('(');
            std::size_t end_pos = line_in_vec[3].find_first_of(')');

            std::string command = line_in_vec[3].substr(0, start_pos);
            std::string options =
                line_in_vec[3].substr(start_pos + 1, end_pos - start_pos - 1);
            // std::cout<<num_serial<<", "<<idx_slot<<", "<<isHV<<",
            // "<<command<<", "<<options<<std::endl;

            std::vector<std::string> vec_options;
            if (options.find(',') == std::string::npos)
                vec_options.push_back(options);
            else {
                std::string options_s;
                std::stringstream options_ss(options);
                while (getline(options_ss, options_s, ',')) {
                    vec_options.push_back(options_s);
                }
            }

            // for(int idx=0; idx<vec_options.size(); idx++)
            //{
            //    std::cout<<vec_options[idx]<<std::endl;
            //}

            // execute commands
            std::string result = "Y";
            ps.setSlot(idx_slot, isHV);

            auto start_time = std::chrono::high_resolution_clock::now();
            if (command == "ping") result = std::to_string(int(ps.ping()));
            if (command == "reset") ps.reset();
            if (command == "identify") result = ps.identify();
            if (command == "turnOn") ps.turnOn(std::stoi(vec_options[0]));
            if (command == "turnOff") ps.turnOff(std::stoi(vec_options[0]));
            if (command == "isOn")
                result =
                    std::to_string(int(ps.isOn(std::stoi(vec_options[0]))));
            if (command == "setCurrentLevel")
                ps.setCurrentLevel(std::stod(vec_options[0]),
                                   std::stoi(vec_options[1]));
            if (command == "getCurrentLevel")
                result = std::to_string(
                    ps.getCurrentLevel(std::stoi(vec_options[0])));
            if (command == "setCurrentProtect")
                ps.setCurrentProtect(std::stod(vec_options[0]),
                                     std::stoi(vec_options[1]));
            if (command == "getCurrentProtect")
                result = std::to_string(
                    ps.getCurrentProtect(std::stoi(vec_options[0])));
            if (command == "measureCurrent")
                result = std::to_string(
                    ps.measureCurrent(std::stoi(vec_options[0])));

            if (command == "setVoltageLevel")
                ps.setVoltageLevel(std::stod(vec_options[0]),
                                   std::stoi(vec_options[1]));
            if (command == "getVoltageLevel")
                result = std::to_string(
                    ps.getVoltageLevel(std::stoi(vec_options[0])));
            if (command == "setVoltageProtect")
                ps.setVoltageProtect(std::stod(vec_options[0]),
                                     std::stoi(vec_options[1]));
            if (command == "getVoltageProtect")
                result = std::to_string(
                    ps.getVoltageProtect(std::stoi(vec_options[0])));
            if (command == "setVoltageUnder")
                ps.setVoltageUnder(std::stod(vec_options[0]),
                                   std::stoi(vec_options[1]));
            if (command == "getVoltageUnder")
                result = std::to_string(
                    ps.getVoltageUnder(std::stoi(vec_options[0])));
            if (command == "measureVoltage")
                result = std::to_string(
                    ps.measureVoltage(std::stoi(vec_options[0])));

            auto end_time = std::chrono::high_resolution_clock::now();
            auto duration_time =
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    end_time - start_time);
            if (duration_time.count() > 20000)
                return 1;  // too long, something stuck, exit the program

            // write result to dev file
            std::cout << "Result = " << result << std::endl;
            std::ofstream file_out((fileDir + "/OUT_" + devFile).c_str());
            std::ifstream file_in_new((fileDir + "/" + devFile).c_str());

            if (file_in_new.is_open()) {
                std::string line_out;
                while (std::getline(file_in_new, line_out)) {
                    if (line_out != line_in)
                        file_out << line_out + "\n";
                    else
                        file_out << line_out + " " + result + "\n";
                }
            }

            file_in_new.close();
            remove((fileDir + "/" + devFile).c_str());
            file_out.flush();
            file_out.close();
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    return 0;
}
