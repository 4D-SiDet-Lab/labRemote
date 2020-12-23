#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "ClimateSensor.h"
#include "NTCSensor.h"
#include "HTS221.h"
#include "Si7021.h"
#include "SHT85.h"
#include "HIH4000.h"
#include "HIH6130.h"

#include "DeviceCom.h"
#include "I2CCom.h"
#include "I2CDevCom.h"
#include "I2CDevComuino.h"

#include "DeviceCalibration.h"
#include "ADCDevice.h"
#include "ADCDevComuino.h"

#include "PCA9548ACom.h"
#ifdef FTDI
  #include "I2CFTDICom.h"
#endif

#include "TextSerialCom.h"

namespace py = pybind11;

class PyClimateSensor : public ClimateSensor {
public:
    using ClimateSensor::ClimateSensor;

    void init() override {
        PYBIND11_OVERLOAD_PURE(
            void,
            ClimateSensor,
            init
        );
    }
    
    void reset() override {
        PYBIND11_OVERLOAD_PURE(
            void,
            ClimateSensor,
            reset
        );
    }
    
    void read() override {
        PYBIND11_OVERLOAD_PURE(
            void,
            ClimateSensor,
            read
        );
    }
    
    float temperature() const override {
        PYBIND11_OVERLOAD_PURE(
            float const,
            ClimateSensor,
            temperature
        );
    }
    
    float humidity() const override {
        PYBIND11_OVERLOAD_PURE(
            float,
            ClimateSensor,
            humidity
        );
    }
    
    float pressure() const override {
        PYBIND11_OVERLOAD_PURE(
            float,
            ClimateSensor,
            pressure
        );
    }
};

template <class Sensor = NTCSensor> class PySensor: public Sensor {
public:
    using Sensor::Sensor;

    void init() override {
        PYBIND11_OVERLOAD(
            void,
            Sensor,
            init
        );
    }
    
    void reset() override {
        PYBIND11_OVERLOAD(
            void,
            Sensor,
            reset
        );
    }
    
    void read() override {
        PYBIND11_OVERLOAD(
            void,
            Sensor,
            read
        );
    }
    
    float temperature() const override {
        PYBIND11_OVERLOAD(
            float const,
            Sensor,
            temperature
        );
    }
    
    float humidity() const override {
        PYBIND11_OVERLOAD(
            float,
            Sensor,
            humidity
        );
    }
    
    float pressure() const override {
        PYBIND11_OVERLOAD(
            float,
            Sensor,
            pressure
        );
    }
    float getRntc(float Vout) {
        PYBIND11_OVERLOAD(
            float,
            Sensor,
            getRntc,
            Vout
        );
    }
};

template <class Sensor = SHT85> class PySensor_w_status: public Sensor {
public:
    using Sensor::Sensor;

    void init() override {
        PYBIND11_OVERLOAD(
            void,
            Sensor,
            init
        );
    }
    
    void reset() override {
        PYBIND11_OVERLOAD(
            void,
            Sensor,
            reset
        );
    }
    
    void read() override {
        PYBIND11_OVERLOAD(
            void,
            Sensor,
            read
        );
    }
    
    unsigned status() const override {
        PYBIND11_OVERLOAD(
            unsigned const,
            Sensor,
            status
        );
    }
    
    float temperature() const override {
        PYBIND11_OVERLOAD(
            float const,
            Sensor,
            temperature
        );
    }
    
    float humidity() const override {
        PYBIND11_OVERLOAD(
            float,
            Sensor,
            humidity
        );
    }
    
    float pressure() const override {
        PYBIND11_OVERLOAD(
            float,
            Sensor,
            pressure
        );
    }
};

template <class Com = DeviceCom> class PyPureVirtualCom : public Com {
public:
    using Com::Com;

    void write_reg32(uint32_t address, uint32_t data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_reg32,
            address,
            data
        );
    }

    void write_reg16(uint32_t address, uint16_t data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_reg16,
            address,
            data
        );
    }

    void write_reg8(uint32_t address, uint8_t data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_reg8,
            address,
            data
        );
    }

    void write_reg32(uint32_t data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_reg32,
            data
        );
    }

    void write_reg16(uint16_t data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_reg16,
            data
        );
    }

    void write_reg8(uint8_t data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_reg8,
            data
        );
    }

    void write_block(uint32_t address, const std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_block,
            address,
            data
        );
    }

    void write_block(const std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            write_block,
            data
        );
    }

    uint32_t read_reg32(uint32_t address) override {
        PYBIND11_OVERLOAD_PURE(
            uint32_t,
            Com,
            read_reg32,
            address
        );
    }

    uint32_t read_reg24(uint32_t address) override {
        PYBIND11_OVERLOAD_PURE(
            uint32_t,
            Com,
            read_reg24,
            address
        );
    }

    uint16_t read_reg16(uint32_t address) override {
        PYBIND11_OVERLOAD_PURE(
            uint16_t,
            Com,
            read_reg16,
            address
        );
    }

    uint8_t read_reg8(uint32_t address) override {
        PYBIND11_OVERLOAD_PURE(
            uint8_t,
            Com,
            read_reg8,
            address
        );
    }

    uint32_t read_reg32() override {
        PYBIND11_OVERLOAD_PURE(
            uint32_t,
            Com,
            read_reg32
        );
    }

    uint32_t read_reg24() override {
        PYBIND11_OVERLOAD_PURE(
            uint32_t,
            Com,
            read_reg24
        );
    }

    uint16_t read_reg16() override {
        PYBIND11_OVERLOAD_PURE(
            uint16_t,
            Com,
            read_reg16
        );
    }

    uint8_t read_reg8() override {
        PYBIND11_OVERLOAD_PURE(
            uint8_t,
            Com,
            read_reg8
        );
    }

    void read_block(uint32_t address, std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            read_block,
            address,
            data
        );
    }

    void read_block(std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            Com,
            read_block,
            data
        );
    }
};

template <class Com = I2CDevCom> class PyCom : public Com {
public:
    using Com::Com;

    void write_reg32(uint32_t address, uint32_t data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_reg32,
            address,
            data
        );
    }

    void write_reg16(uint32_t address, uint16_t data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_reg16,
            address,
            data
        );
    }

    void write_reg8(uint32_t address, uint8_t data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_reg8,
            address,
            data
        );
    }

    void write_reg32(uint32_t data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_reg32,
            data
        );
    }

    void write_reg16(uint16_t data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_reg16,
            data
        );
    }

    void write_reg8(uint8_t data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_reg8,
            data
        );
    }

    void write_block(uint32_t address, const std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_block,
            address,
            data
        );
    }

    void write_block(const std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            write_block,
            data
        );
    }

    uint32_t read_reg32(uint32_t address) override {
        PYBIND11_OVERLOAD(
            uint32_t,
            Com,
            read_reg32,
            address
        );
    }

    uint32_t read_reg24(uint32_t address) override {
        PYBIND11_OVERLOAD(
            uint32_t,
            Com,
            read_reg24,
            address
        );
    }

    uint16_t read_reg16(uint32_t address) override {
        PYBIND11_OVERLOAD(
            uint16_t,
            Com,
            read_reg16,
            address
        );
    }

    uint8_t read_reg8(uint32_t address) override {
        PYBIND11_OVERLOAD(
            uint8_t,
            Com,
            read_reg8,
            address
        );
    }

    uint32_t read_reg32() override {
        PYBIND11_OVERLOAD(
            uint32_t,
            Com,
            read_reg32
        );
    }

    uint32_t read_reg24() override {
        PYBIND11_OVERLOAD(
            uint32_t,
            Com,
            read_reg24
        );
    }

    uint16_t read_reg16() override {
        PYBIND11_OVERLOAD(
            uint16_t,
            Com,
            read_reg16
        );
    }

    uint8_t read_reg8() override {
        PYBIND11_OVERLOAD(
            uint8_t,
            Com,
            read_reg8
        );
    }

    void read_block(uint32_t address, std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            read_block,
            address,
            data
        );
    }

    void read_block(std::vector<uint8_t>& data) override {
        PYBIND11_OVERLOAD(
            void,
            Com,
            read_block,
            data
        );
    }
};

class PyDeviceCalibration : public DeviceCalibration {
public:
    using DeviceCalibration::DeviceCalibration;
    double calibrate(int32_t counts) override {
        PYBIND11_OVERLOAD_PURE(
            double,
            DeviceCalibration,
            calibrate,
            counts
        );
    }
    int32_t uncalibrate(double value) override {
        PYBIND11_OVERLOAD_PURE(
            int32_t,
            DeviceCalibration,
            uncalibrate,
            value
        );
    }   
};

template <class ADC = ADCDevice> class PyADC : public ADC {
public:
    using ADC::ADC;

    void setCalibration(std::shared_ptr<DeviceCalibration> calibration) {
        PYBIND11_OVERLOAD(
            void,
            ADC,
            setCalibration,
            calibration
        );
    }

    void setCalibration(uint8_t ch, std::shared_ptr<DeviceCalibration> calibration) {
        PYBIND11_OVERLOAD(
            void,
            ADC,
            setCalibration,
            ch,
            calibration
        );
    }
    
    double read() {
        PYBIND11_OVERLOAD(
            double,
            ADC,
            read
        );
    }
    
    double read(uint8_t ch) {
        PYBIND11_OVERLOAD(
            double,
            ADC,
            read,
            ch
        );
    }
    
    void read(const std::vector<uint8_t>& chs, std::vector<double>& data) {
        PYBIND11_OVERLOAD(
            void,
            ADC,
            read,
            chs,
            data
        );
    }
    
    int32_t readCount() override {
        PYBIND11_OVERLOAD_PURE(
            int32_t,
            ADC,
            readCount
        );
    }
    
    int32_t readCount(uint8_t ch) override {
        PYBIND11_OVERLOAD_PURE(
            int32_t,
            ADC,
            readCount,
            ch
        );
    }

    void readCount(const std::vector<uint8_t>& chs, std::vector<int32_t>& data) override {
        PYBIND11_OVERLOAD_PURE(
            void,
            ADC,
            readCount,
            chs,
            data
        );
    }
};


void register_devcom(py::module& m) {
  py::class_<ClimateSensor, PyClimateSensor, std::shared_ptr<ClimateSensor>>(m, "ClimateSensor")
    .def(py::init<>())
    .def("init", &ClimateSensor::init)
    .def("reset", &ClimateSensor::reset)
    .def("read", &ClimateSensor::read)
    .def("temperature", &ClimateSensor::temperature)
    .def("humidity", &ClimateSensor::humidity)
    .def("pressure", &ClimateSensor::pressure)
    .def("dewPoint", &ClimateSensor::dewPoint);
 
  py::class_<NTCSensor, PySensor<NTCSensor>, ClimateSensor, std::shared_ptr<NTCSensor>>(m, "NTCSensor");

  py::class_<HTS221, PySensor_w_status<HTS221>, ClimateSensor, std::shared_ptr<HTS221>>(m, "HTS221")
    .def(py::init<std::shared_ptr<I2CCom>>())
    .def("status", &HTS221::status);

  py::class_<Si7021, PySensor<Si7021>, ClimateSensor, std::shared_ptr<Si7021>>(m, "Si7021")
    .def(py::init<std::shared_ptr<I2CCom>>());

  py::class_<SHT85, PySensor_w_status<SHT85>, ClimateSensor, std::shared_ptr<SHT85>>(m, "SHT85")
    .def(py::init<std::shared_ptr<I2CCom>>())
    .def("status", &SHT85::status);
  
  py::class_<HIH4000, PySensor<HIH4000>, ClimateSensor, std::shared_ptr<HIH4000>>(m, "HIH4000")
    .def(py::init<uint8_t, std::shared_ptr<ADCDevice>, std::shared_ptr<ClimateSensor>>())
    .def(py::init<uint8_t, std::shared_ptr<ADCDevice>, std::shared_ptr<ClimateSensor>, float>())
    .def(py::init<uint8_t, std::shared_ptr<ADCDevice>, std::shared_ptr<ClimateSensor>, float, float>());
  
  py::class_<HIH6130, PySensor_w_status<HIH6130>, ClimateSensor, std::shared_ptr<HIH6130>>(m, "HIH6130")
    .def(py::init<std::shared_ptr<I2CCom>>())
    .def("status", &HIH6130::status);
  
  py::class_<DeviceCom, PyPureVirtualCom<DeviceCom>, std::shared_ptr<DeviceCom>>(m, "DeviceCom")
    .def(py::init<>())
    .def("write_reg32", (void (DeviceCom::*)(uint32_t address, uint32_t data)) &DeviceCom::write_reg32)
    .def("write_reg16", (void (DeviceCom::*)(uint32_t address, uint16_t data)) &DeviceCom::write_reg16)
    .def("write_reg8", (void (DeviceCom::*)(uint32_t address, uint8_t data)) &DeviceCom::write_reg8)
    .def("write_reg32", (void (DeviceCom::*)(uint32_t data)) &DeviceCom::write_reg32)
    .def("write_reg16", (void (DeviceCom::*)(uint16_t data)) &DeviceCom::write_reg16)
    .def("write_reg8", (void (DeviceCom::*)(uint8_t data)) &DeviceCom::write_reg8)
    .def("write_block", (void (DeviceCom::*)(uint32_t address, const std::vector<uint8_t>& data)) &DeviceCom::write_block)
    .def("write_block", (void (DeviceCom::*)(const std::vector<uint8_t>& data)) &DeviceCom::write_block)
    .def("read_reg32", (uint32_t (DeviceCom::*)(uint32_t address)) &DeviceCom::read_reg32)
    .def("read_reg24", (uint32_t (DeviceCom::*)(uint32_t address)) &DeviceCom::read_reg24)
    .def("read_reg16", (uint16_t (DeviceCom::*)(uint32_t address)) &DeviceCom::read_reg16)
    .def("read_reg8", (uint8_t (DeviceCom::*)(uint32_t address)) &DeviceCom::read_reg8)
    .def("read_reg32", (uint32_t (DeviceCom::*)()) &DeviceCom::read_reg32)
    .def("read_reg24", (uint32_t (DeviceCom::*)()) &DeviceCom::read_reg24)
    .def("read_reg16", (uint16_t (DeviceCom::*)()) &DeviceCom::read_reg16)
    .def("read_reg8", (uint8_t (DeviceCom::*)()) &DeviceCom::read_reg8)
    .def("read_block", (void (DeviceCom::*)(uint32_t address, std::vector<uint8_t>& data)) &DeviceCom::read_block)
    .def("read_block", (void (DeviceCom::*)(std::vector<uint8_t>& data)) &DeviceCom::read_block);
  
  py::class_<I2CCom, PyPureVirtualCom<I2CCom>, DeviceCom, std::shared_ptr<I2CCom>>(m, "I2CCom")
    .def(py::init<uint8_t>())
    .def("setDeviceAddr", &I2CCom::setDeviceAddr)
    .def("deviceAddr", &I2CCom::deviceAddr);
  
  py::class_<I2CDevCom, PyCom<I2CDevCom>, I2CCom, std::shared_ptr<I2CDevCom>>(m, "I2CDevCom")
    .def(py::init<uint8_t, const std::string&>());
  
  py::class_<I2CDevComuino, PyCom<I2CDevComuino>, I2CCom, std::shared_ptr<I2CDevComuino>>(m, "I2CDevComuino")
    .def(py::init<uint8_t, std::shared_ptr<TextSerialCom>>());

  py::class_<DeviceCalibration, PyDeviceCalibration, std::shared_ptr<DeviceCalibration>>(m, "DeviceCalibration")
    .def(py::init<>())
    .def("calibrate", &DeviceCalibration::calibrate)
    .def("uncalibrate", &DeviceCalibration::uncalibrate);
    
  py::class_<ADCDevice, PyADC<ADCDevice>, std::shared_ptr<ADCDevice>>(m, "ADCDevice")
    .def(py::init<std::shared_ptr<DeviceCalibration>>())
    .def("setCalibration", (void (ADCDevice::*)(std::shared_ptr<DeviceCalibration> calibration)) &ADCDevice::setCalibration)
    .def("setCalibration", (void (ADCDevice::*)(uint8_t ch, std::shared_ptr<DeviceCalibration> calibration)) &ADCDevice::setCalibration)
    .def("read", (double (ADCDevice::*)()) &ADCDevice::read)
    .def("read", (double (ADCDevice::*)(uint8_t ch)) &ADCDevice::read)
    .def("read", (void (ADCDevice::*)(const std::vector<uint8_t>& chs, std::vector<double>& data)) &ADCDevice::read)
    .def("readCount", (int32_t (ADCDevice::*)()) &ADCDevice::readCount)
    .def("readCount", (int32_t (ADCDevice::*)(uint8_t ch)) &ADCDevice::readCount)
    .def("readCount", (void (ADCDevice::*)(const std::vector<uint8_t>& chs, std::vector<int32_t>& data)) &ADCDevice::readCount);
  
  py::class_<ADCDevComuino, PyADC<ADCDevComuino>, ADCDevice, std::shared_ptr<ADCDevComuino>>(m, "ADCDevComuino")
    .def(py::init<double, std::shared_ptr<TextSerialCom>>())
    .def("readCount", (int32_t (ADCDevComuino::*)()) &ADCDevComuino::readCount)
    .def("readCount", (int32_t (ADCDevComuino::*)(uint8_t ch)) &ADCDevComuino::readCount)
    .def("readCount", (void (ADCDevComuino::*)(const std::vector<uint8_t>& chs, std::vector<int32_t>& data)) &ADCDevComuino::readCount);
  
#ifdef FTDI
  py::class_<I2CFTDICom, PyCom<I2CFTDICom>, I2CCom, std::shared_ptr<I2CFTDICom>>(m, "I2CFTDICom")
    .def(py::init<uint8_t>());
#endif
  
  py::class_<PCA9548ACom, PyCom<PCA9548ACom>, I2CCom, std::shared_ptr<PCA9548ACom>>(m, "PCA9548ACom")
    .def(py::init<uint8_t, uint8_t, std::shared_ptr<I2CCom>>());
}
