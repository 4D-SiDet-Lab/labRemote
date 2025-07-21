#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "AgilentE3631APs.h"
#include "AgilentE3634APs.h"
#include "AgilentE364xAPs.h"
#include "AgilentPs.h"
#include "Bk16XXPs.h"
#include "DT5471NPs.h"
#include "DT5472NPs.h"
#include "DT54xxPs.h"
#include "DT8032NPs.h"
#include "DT8032Ps.h"
#include "DT8033NPs.h"
#include "DT803xPs.h"
#include "IPowerSupply.h"
#include "IsegPs.h"
#include "IsegSHR20xxPs.h"
#include "Keithley22XX.h"
#include "Keithley24XX.h"
#include "PowerSupplyChannel.h"
#include "PowerSupplyRegistry.h"
#include "RS_HMP2020.h"
#include "RS_HMP4040.h"
#include "RS_NGP804.h"
#include "RigolDP832.h"
#include "SCPIPs.h"
#include "SorensenPs.h"
#include "TTIXXXDPPs.h"
#include "TTIXXXSPPs.h"
#include "TTIXXXTPPs.h"
#include "Tenma72133XX.h"
#include "Tenma722XXX.h"
#include "nlohmann/json.hpp"
#include "pybind11_json/pybind11_json.hpp"

namespace py = pybind11;
namespace nl = nlohmann;

class PyIPowerSupply : public IPowerSupply {
 public:
    /* Inherit the constructors */
    using IPowerSupply::IPowerSupply;

    void setConfiguration(const nl::json &config) override {
        PYBIND11_OVERLOAD(void, IPowerSupply, setConfiguration, config);
    }
    bool ping() override { PYBIND11_OVERLOAD_PURE(bool, IPowerSupply, ping, ); }
    void checkCompatibilityList() override {
        PYBIND11_OVERLOAD(void, IPowerSupply, checkCompatibilityList, );
    }
    void reset() override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, reset, );
    }
    std::vector<std::string> getListOfModels() override {
        PYBIND11_OVERLOAD(std::vector<std::string>, IPowerSupply,
                          getListOfModels, );
    }
    std::string identify() override {
        PYBIND11_OVERLOAD_PURE(std::string, IPowerSupply, identify, );
    }
    void turnOn(unsigned channel = 0, bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, turnOn, channel);
    }
    void turnOnAll(bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, turnOnAll, );
    }
    void turnOff(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, turnOff, channel);
    }
    void turnOffAll() override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, turnOffAll, );
    }
    bool isOn(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(bool, IPowerSupply, isOn, channel);
    }
    void rampCurrentLevel(double cur, double rate, unsigned channel = 0,
                          bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, rampCurrentLevel, cur, rate,
                               channel);
    }
    void setCurrentLevel(double cur, unsigned channel = 0,
                         bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, setCurrentLevel, cur,
                               channel);
    }
    double getCurrentLevel(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(double, IPowerSupply, getCurrentLevel, channel);
    }
    void setCurrentProtect(double cur, unsigned channel = 0,
                           bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, setCurrentProtect, cur,
                               channel);
    }
    double getCurrentProtect(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(double, IPowerSupply, getCurrentProtect,
                               channel);
    }
    double measureCurrent(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(double, IPowerSupply, measureCurrent, channel);
    }
    void rampVoltageLevel(double volt, double rate, unsigned channel = 0,
                          bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, rampVoltageLevel, volt, rate,
                               channel);
    }
    void setVoltageLevel(double volt, unsigned channel = 0,
                         bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, setVoltageLevel, volt,
                               channel);
    }
    double getVoltageLevel(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(double, IPowerSupply, getVoltageLevel, channel);
    }
    void setVoltageProtect(double volt, unsigned channel = 0,
                           bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, setVoltageProtect, volt,
                               channel);
    }
    double getVoltageProtect(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(double, IPowerSupply, getVoltageProtect,
                               channel);
    }
    double measureVoltage(unsigned channel = 0) override {
        PYBIND11_OVERLOAD_PURE(double, IPowerSupply, measureVoltage, channel);
    }
};

// template trampoline to reduce code duplication
template <class PSBase = AgilentPs>
class PyPS : public PSBase {
 public:
    /* Inherit the constructors */
    using PSBase::PSBase;

    bool ping() override { PYBIND11_OVERLOAD(bool, PSBase, ping, ); }
    std::string identify() override {
        PYBIND11_OVERLOAD(std::string, PSBase, identify, );
    }
    void reset() override { PYBIND11_OVERLOAD(void, PSBase, reset, ); }
    void turnOn(unsigned channel, bool critical = true) override {
        PYBIND11_OVERLOAD(void, PSBase, turnOn, channel);
    }
    void turnOff(unsigned channel) override {
        PYBIND11_OVERLOAD(void, PSBase, turnOff, channel);
    }
    void rampCurrentLevel(double cur, double rate, unsigned channel = 0,
                          bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, rampCurrentLevel, cur, rate,
                               channel);
    }
    void setCurrentLevel(double cur, unsigned channel = 0,
                         bool critical = true) override {
        PYBIND11_OVERLOAD(void, PSBase, setCurrentLevel, cur, channel);
    }
    double getCurrentLevel(unsigned channel = 0) override {
        PYBIND11_OVERLOAD(double, PSBase, getCurrentLevel, channel);
    }
    void setCurrentProtect(double cur, unsigned channel = 0,
                           bool critical = true) override {
        PYBIND11_OVERLOAD(void, PSBase, setCurrentProtect, cur, channel);
    }
    double getCurrentProtect(unsigned channel = 0) override {
        PYBIND11_OVERLOAD(double, PSBase, getCurrentProtect, channel);
    }
    double measureCurrent(unsigned channel = 0) override {
        PYBIND11_OVERLOAD(double, PSBase, measureCurrent, channel);
    }
    void rampVoltageLevel(double volt, double rate, unsigned channel = 0,
                          bool critical = true) override {
        PYBIND11_OVERLOAD_PURE(void, IPowerSupply, rampVoltageLevel, volt, rate,
                               channel);
    }
    void setVoltageLevel(double volt, unsigned channel = 0,
                         bool critical = true) override {
        PYBIND11_OVERLOAD(void, PSBase, setVoltageLevel, volt, channel);
    }
    double getVoltageLevel(unsigned channel = 0) override {
        PYBIND11_OVERLOAD(double, PSBase, getVoltageLevel, channel);
    }
    void setVoltageProtect(double volt, unsigned channel = 0,
                           bool critical = true) override {
        PYBIND11_OVERLOAD(void, PSBase, setVoltageProtect, volt, channel);
    }
    double getVoltageProtect(unsigned channel = 0) override {
        PYBIND11_OVERLOAD(double, PSBase, getVoltageProtect, channel);
    }
    double measureVoltage(unsigned channel = 0) override {
        PYBIND11_OVERLOAD(double, PSBase, measureVoltage, channel);
    }
};

void register_ps(py::module &m) {
    py::class_<IPowerSupply, PyIPowerSupply, std::shared_ptr<IPowerSupply>>(
        m, "IPowerSupply")
        .def(py::init<const std::string &>())
        .def("setCom", &IPowerSupply::setCom)
        .def("setConfiguration", &IPowerSupply::setConfiguration)
        .def("ping", &IPowerSupply::ping)
        .def("checkCompatibilityList", &IPowerSupply::checkCompatibilityList)
        .def("reset", &IPowerSupply::reset)
        .def("getListOfModels", &IPowerSupply::getListOfModels)
        .def("identify", &IPowerSupply::identify)
        .def("turnOn", &IPowerSupply::turnOn, py::arg("channel") = 0,
             py::arg("critical") = true)
        .def("turnOnAll", &IPowerSupply::turnOnAll, py::arg("critical") = true)
        .def("turnOff", &IPowerSupply::turnOff, py::arg("channel") = 0)
        .def("turnOffAll", &IPowerSupply::turnOffAll)
        .def("isOn", &IPowerSupply::isOn, py::arg("channel") = 0)
        .def("rampCurrentLevel", &IPowerSupply::rampCurrentLevel,
             py::arg("current"), py::arg("rate"), py::arg("channel") = 0,
             py::arg("critical") = true)
        .def("setCurrentLevel", &IPowerSupply::setCurrentLevel,
             py::arg("current"), py::arg("channel") = 0,
             py::arg("critical") = true)
        .def("getCurrentLevel", &IPowerSupply::getCurrentLevel,
             py::arg("channel") = 0)
        .def("setCurrentProtect", &IPowerSupply::setCurrentProtect,
             py::arg("current"), py::arg("channel") = 0,
             py::arg("critical") = true)
        .def("getCurrentProtect", &IPowerSupply::getCurrentProtect,
             py::arg("channel") = 0)
        .def("measureCurrent", &IPowerSupply::measureCurrent,
             py::arg("channel") = 0)
        .def("rampVoltageLevel", &IPowerSupply::rampVoltageLevel,
             py::arg("voltage"), py::arg("rate"), py::arg("channel") = 0,
             py::arg("critical") = true)
        .def("setVoltageLevel", &IPowerSupply::setVoltageLevel,
             py::arg("voltage"), py::arg("channel") = 0,
             py::arg("critical") = true)
        .def("getVoltageLevel", &IPowerSupply::getVoltageLevel,
             py::arg("channel") = 0)
        .def("setVoltageProtect", &IPowerSupply::setVoltageProtect,
             py::arg("voltage"), py::arg("channel") = 0,
             py::arg("critical") = true)
        .def("getVoltageProtect", &IPowerSupply::getVoltageProtect,
             py::arg("channel") = 0)
        .def("measureVoltage", &IPowerSupply::measureVoltage,
             py::arg("channel") = 0);

    py::class_<SCPIPs, PyPS<SCPIPs>, IPowerSupply, std::shared_ptr<SCPIPs>>(
        m, "SCPIPs")
        .def(py::init<const std::string &, std::vector<std::string> &,
                      unsigned>(),
             py::arg("name"), py::arg("models") = py::list(),
             py::arg("maxChannels") = 0);

    py::class_<AgilentPs, SCPIPs, std::shared_ptr<AgilentPs>>(m, "AgilentPs")
        .def(py::init<const std::string &, std::vector<std::string> &,
                      unsigned>(),
             py::arg("name"), py::arg("models") = py::list(),
             py::arg("maxChannels") = 0)
        .def("beepOff", &AgilentPs::beepOff);

    py::class_<AgilentE3631APs, AgilentPs, std::shared_ptr<AgilentE3631APs>>(
        m, "AgilentE3631APs")
        .def(py::init<const std::string &>());

    py::class_<AgilentE364xAPs, AgilentPs, std::shared_ptr<AgilentE364xAPs>>(
        m, "AgilentE364xAPs")
        .def(py::init<const std::string &>());

    py::class_<AgilentE3634APs, AgilentPs, std::shared_ptr<AgilentE3634APs>>(
        m, "AgilentE3634APs")
        .def(py::init<const std::string &>());

    py::class_<Bk16XXPs, PyPS<Bk16XXPs>, IPowerSupply,
               std::shared_ptr<Bk16XXPs>>(m, "Bk16XXPs")
        .def(py::init<const std::string &>());

    py::class_<DT54xxPs, PyPS<DT54xxPs>, IPowerSupply,
               std::shared_ptr<DT54xxPs>>
        py_DT54xxPs(m, "DT54xxPs");

    py_DT54xxPs
        .def(py::init<const std::string &, const std::vector<std::string> &,
                      IPowerSupply::Polarity, double>())
        .def("status", &DT54xxPs::status)
        .def("polarity", &DT54xxPs::polarity)
        .def("setIMonRange", &DT54xxPs::setIMonRange)
        .def("getIMonRange", &DT54xxPs::getIMonRange);

    py::enum_<DT54xxPs::Status>(py_DT54xxPs, "Status")
        .value("On", DT54xxPs::Status::On)
        .value("RampingUp", DT54xxPs::Status::RampingUp)
        .value("RampingDown", DT54xxPs::Status::RampingDown)
        .value("OVC", DT54xxPs::Status::OVC)
        .value("OVV", DT54xxPs::Status::OVV)
        .value("UNV", DT54xxPs::Status::UNV)
        .value("MAXV", DT54xxPs::Status::MAXV)
        .value("Trip", DT54xxPs::Status::Trip)
        .value("OVT", DT54xxPs::Status::OVT)
        .value("Disabled", DT54xxPs::Status::Disabled)
        .value("Kill", DT54xxPs::Status::Kill)
        .value("Interlock", DT54xxPs::Status::Interlock)
        .value("CalError", DT54xxPs::Status::CalError);

    py::enum_<DT54xxPs::Polarity>(py_DT54xxPs, "Polarity")
        .value("Positive", IPowerSupply::Polarity::Positive)
        .value("Negative", IPowerSupply::Polarity::Negative);

    py::enum_<DT54xxPs::IMonRange>(py_DT54xxPs, "IMonRange")
        .value("High", DT54xxPs::IMonRange::High)
        .value("Low", DT54xxPs::IMonRange::Low);

    py::class_<DT5471NPs, DT54xxPs, std::shared_ptr<DT5471NPs>>(m, "DT5471NPs")
        .def(py::init<const std::string &>());

    py::class_<DT5472NPs, DT54xxPs, std::shared_ptr<DT5472NPs>>(m, "DT5472NPs")
        .def(py::init<const std::string &>());

    py::class_<DT803xPs, PyPS<DT803xPs>, IPowerSupply,
               std::shared_ptr<DT803xPs>>(m, "DT803xPs")
        .def(py::init<const std::string &>());

    py::class_<DT8032Ps, PyPS<DT8032Ps>, IPowerSupply,
               std::shared_ptr<DT8032Ps>>(m, "DT8032Ps")
        .def(py::init<const std::string &>());

    py::class_<DT8032NPs, PyPS<DT8032NPs>, IPowerSupply,
               std::shared_ptr<DT8032NPs>>(m, "DT8032NPs")
        .def(py::init<const std::string &>());

    py::class_<DT8033NPs, PyPS<DT8033NPs>, IPowerSupply,
               std::shared_ptr<DT8033NPs>>(m, "DT8033NPs")
        .def(py::init<const std::string &>());

    py::class_<IsegPs, PyPS<IsegPs>, IPowerSupply, std::shared_ptr<IsegPs>>(
        m, "IsegPs")
        .def(py::init<const std::string &, std::vector<std::string> &,
                      unsigned>(),
             py::arg("name"), py::arg("models") = py::list(),
             py::arg("maxChannels") = 0);

    py::class_<IsegSHR20xxPs, IsegPs, std::shared_ptr<IsegSHR20xxPs>>(
        m, "IsegSHR20xxPs")
        .def(py::init<const std::string &>());

    py::class_<Keithley22XX, PyPS<Keithley22XX>, IPowerSupply,
               std::shared_ptr<Keithley22XX>>(m, "Keithley22XX")
        .def(py::init<const std::string &>());

    py::class_<Keithley24XX, PyPS<Keithley24XX>, IPowerSupply,
               std::shared_ptr<Keithley24XX>>(m, "Keithley24XX")
        .def(py::init<const std::string &>())
        .def("autoCurrentRange", &Keithley24XX::autoCurrentRange)
        .def("setCurrentRange", &Keithley24XX::setCurrentRange)
        .def("autoVoltageRange", &Keithley24XX::autoVoltageRange)
        .def("setVoltageRange", &Keithley24XX::setVoltageRange);

    py::class_<RS_HMP4040, SCPIPs, std::shared_ptr<RS_HMP4040>>(m, "RS_HMP4040")
        .def(py::init<const std::string &>());

    py::class_<RS_HMP2020, SCPIPs, std::shared_ptr<RS_HMP2020>>(m, "RS_HMP2020")
        .def(py::init<const std::string &>());

    py::class_<RS_NGP804, SCPIPs, std::shared_ptr<RS_NGP804>>(m, "RS_NGP804")
        .def(py::init<const std::string &>());

    py::class_<RigolDP832, SCPIPs, std::shared_ptr<RigolDP832>>(m, "RigolDP832")
        .def(py::init<const std::string &>());

    py::class_<SorensenPs, PyPS<SorensenPs>, IPowerSupply,
               std::shared_ptr<SorensenPs>>(m, "SorensenPs")
        .def(py::init<const std::string &>());

    py::class_<Tenma72133XX, PyPS<Tenma72133XX>, IPowerSupply,
               std::shared_ptr<Tenma72133XX>>(m, "Tenma72133XX")
        .def(py::init<const std::string &>())
        .def("isOCP", &Tenma72133XX::isOCP)
        .def("isOVP", &Tenma72133XX::isOVP)
        .def("getStatus", &Tenma72133XX::getStatus)
        .def("saveSetting", &Tenma72133XX::saveSetting)
        .def("recallSetting", &Tenma72133XX::recallSetting)
        .def("OCPOn", &Tenma72133XX::OCPOn)
        .def("OCPOff", &Tenma72133XX::OCPOff)
        .def("setCurrentSlope", &Tenma72133XX::setCurrentSlope)
        .def("getCurrentSlope", &Tenma72133XX::getCurrentSlope)
        .def("setCurrentPriority", &Tenma72133XX::setCurrentPriority)
        .def("OVPOn", &Tenma72133XX::OVPOn)
        .def("OVPOff", &Tenma72133XX::OVPOff)
        .def("setVoltageSlope", &Tenma72133XX::setVoltageSlope)
        .def("getVoltageSlope", &Tenma72133XX::getVoltageSlope)
        .def("setVoltagePriority", &Tenma72133XX::setVoltagePriority);

    py::class_<Tenma722XXX, PyPS<Tenma722XXX>, IPowerSupply,
               std::shared_ptr<Tenma722XXX>>(m, "Tenma722XXX")
        .def(py::init<const std::string &>())
        .def("saveSetting", &Tenma722XXX::saveSetting)
        .def("recallSetting", &Tenma722XXX::recallSetting);

    py::class_<TTIPs, PyPS<TTIPs>, IPowerSupply, std::shared_ptr<TTIPs>>(
        m, "TTIPs")
        .def(py::init<const std::string &>());

    py::class_<TTIXXXTPPs, PyPS<TTIXXXTPPs>, TTIPs,
               std::shared_ptr<TTIXXXTPPs>>(m, "TTIXXXTPPs")
        .def(py::init<const std::string &>());

    py::class_<TTIXXXDPPs, PyPS<TTIXXXDPPs>, TTIPs,
               std::shared_ptr<TTIXXXDPPs>>(m, "TTIXXXDPPs")
        .def(py::init<const std::string &>());

    py::class_<TTIXXXSPPs, PyPS<TTIXXXSPPs>, TTIPs,
               std::shared_ptr<TTIXXXSPPs>>(m, "TTIXXXSPPs")
        .def(py::init<const std::string &>());

    py::class_<PowerSupplyChannel, std::shared_ptr<PowerSupplyChannel>>(
        m, "PowerSupplyChannel")
        .def(py::init<const std::string &, std::shared_ptr<IPowerSupply>,
                      unsigned>())
        .def("getName", &PowerSupplyChannel::getName)
        .def("getPowerSupply", &PowerSupplyChannel::getPowerSupply)
        .def("getChannel", &PowerSupplyChannel::getChannel)
        .def("setProgram", &PowerSupplyChannel::setProgram)
        .def("program", &PowerSupplyChannel::program)
        .def("turnOn", &PowerSupplyChannel::turnOn)
        .def("turnOff", &PowerSupplyChannel::turnOff)
        .def("isOn", &PowerSupplyChannel::isOn)
        .def("rampCurrentLevel", &PowerSupplyChannel::rampCurrentLevel)
        .def("setCurrentLevel", &PowerSupplyChannel::setCurrentLevel)
        .def("getCurrentLevel", &PowerSupplyChannel::getCurrentLevel)
        .def("setCurrentProtect", &PowerSupplyChannel::setCurrentProtect)
        .def("measureCurrent", &PowerSupplyChannel::measureCurrent)
        .def("rampVoltageLevel", &PowerSupplyChannel::rampVoltageLevel)
        .def("setVoltageLevel", &PowerSupplyChannel::setVoltageLevel)
        .def("getVoltageLevel", &PowerSupplyChannel::getVoltageLevel)
        .def("setVoltageProtect", &PowerSupplyChannel::setVoltageProtect)
        .def("measureVoltage", &PowerSupplyChannel::measureVoltage);

    m.def("listPowerSupply", &EquipRegistry::listPowerSupply);
}
