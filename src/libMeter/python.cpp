#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "pybind11_json/pybind11_json.hpp"

// std/stl
#include <string>
#include <vector>

// labRemote
#include "DMM6500.h"
#include "ICom.h"
#include "IMeter.h"

namespace py = pybind11;

class PyIMeter : public IMeter {
 public:
    using IMeter::IMeter;
    void setCom(std::shared_ptr<ICom> com) override {
        PYBIND11_OVERLOAD(void, IMeter, setCom, com);
    }
    void setConfiguration(const nlohmann::json& config) override {
        PYBIND11_OVERLOAD(void, IMeter, setConfiguration, config);
    }
    bool ping(unsigned dev) override {
        PYBIND11_OVERLOAD(bool, IMeter, ping, dev);
    }
    void reset() override { PYBIND11_OVERLOAD_PURE(void, IMeter, reset, ); }
    void checkCompatibilityList() override {
        PYBIND11_OVERLOAD(void, IMeter, checkCompatibilityList, );
    }
    std::vector<std::string> getListOfModels() {
        PYBIND11_OVERLOAD(std::vector<std::string>, IMeter, getListOfModels, );
    }
    std::string identify() override {
        PYBIND11_OVERLOAD_PURE(std::string, IMeter, identify, );
    }
    double measureDCV(unsigned channel) override {
        PYBIND11_OVERLOAD(double, IMeter, measureDCV, channel);
    }
    std::vector<double> measureDCV(
        const std::vector<unsigned>& channels) override {
        PYBIND11_OVERLOAD(std::vector<double>, IMeter, measureDCV, channels);
    }
    double measureDCI(unsigned channel) override {
        PYBIND11_OVERLOAD(double, IMeter, measureDCI, channel);
    }
    std::vector<double> measureDCI(
        const std::vector<unsigned>& channels) override {
        PYBIND11_OVERLOAD(std::vector<double>, IMeter, measureDCI, channels);
    }
    double measureRES(unsigned channel, bool use4w) override {
        PYBIND11_OVERLOAD(double, IMeter, measureRES, channel, use4w);
    }
    std::vector<double> measureRES(
        const std::vector<unsigned>& channels) override {
        PYBIND11_OVERLOAD(std::vector<double>, IMeter, measureRES, channels);
    }
    double measureCAP(unsigned channel) override {
        PYBIND11_OVERLOAD(double, IMeter, measureCAP, channel);
    }
    std::vector<double> measureCAP(
        const std::vector<unsigned>& channels) override {
        PYBIND11_OVERLOAD(std::vector<double>, IMeter, measureCAP, channels);
    }
};  // PyIMeter

void register_meter(py::module& m) {
    py::class_<IMeter, PyIMeter, std::shared_ptr<IMeter>>(m, "IMeter")
        .def(py::init<const std::string&, std::vector<std::string>>())
        .def("setCom", &IMeter::setCom)
        .def("setConfiguration", &IMeter::setConfiguration)
        .def("ping", &IMeter::ping)
        .def("reset", &IMeter::reset)
        .def("checkCompatibilityList", &IMeter::checkCompatibilityList)
        .def("getListOfModels", &IMeter::getListOfModels)
        .def("identify", &IMeter::identify)
        .def("measureDCV",
             static_cast<double (IMeter::*)(unsigned)>(&IMeter::measureDCV))
        .def("measureDCV",
             static_cast<std::vector<double> (IMeter::*)(
                 const std::vector<unsigned>&)>(&IMeter::measureDCV))
        .def("measureDCI",
             static_cast<double (IMeter::*)(unsigned)>(&IMeter::measureDCI))
        .def("measureDCI",
             static_cast<std::vector<double> (IMeter::*)(
                 const std::vector<unsigned>&)>(&IMeter::measureDCI))
        .def("measureRES", static_cast<double (IMeter::*)(unsigned, bool)>(
                               &IMeter::measureRES))
        .def("measureRES",
             static_cast<std::vector<double> (IMeter::*)(
                 const std::vector<unsigned>&)>(&IMeter::measureRES))
        .def("measureCAP",
             static_cast<double (IMeter::*)(unsigned)>(&IMeter::measureCAP))
        .def("measureCAP",
             static_cast<std::vector<double> (IMeter::*)(
                 const std::vector<unsigned>&)>(&IMeter::measureCAP));

    // DMM6500
    py::class_<DMM6500, IMeter, std::shared_ptr<DMM6500>>(m, "DMM6500")
        .def(py::init<const std::string&>())
        .def("ping", &DMM6500::ping)
        .def("identify", &DMM6500::identify)
        .def("reset", &DMM6500::reset)
        .def("measureDCV",
             static_cast<double (DMM6500::*)(unsigned)>(&DMM6500::measureDCV))
        .def("measureDCV",
             static_cast<std::vector<double> (DMM6500::*)(
                 const std::vector<unsigned>&)>(&DMM6500::measureDCV))
        .def("measureDCI",
             static_cast<double (DMM6500::*)(unsigned)>(&DMM6500::measureDCI))
        .def("measureDCI",
             static_cast<std::vector<double> (DMM6500::*)(
                 const std::vector<unsigned>&)>(&DMM6500::measureDCI))
        .def("measureRES", static_cast<double (DMM6500::*)(unsigned, bool)>(
                               &DMM6500::measureRES))
        .def("measureRES",
             static_cast<std::vector<double> (DMM6500::*)(
                 const std::vector<unsigned>&)>(&DMM6500::measureRES))
        .def("measureCAP",
             static_cast<double (DMM6500::*)(unsigned)>(&DMM6500::measureCAP))
        .def("measureCAP",
             static_cast<std::vector<double> (DMM6500::*)(
                 const std::vector<unsigned>&)>(&DMM6500::measureCAP));
}  // register_meter
