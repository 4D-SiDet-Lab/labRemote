#ifndef AD799X_H
#define AD799X_H

#include <stdint.h>

#include <map>
#include <memory>

#include "ADCDevice.h"
#include "I2CCom.h"

struct AD799XModelInfo {
    int32_t NumChannels;
    int32_t MaxValue;
};

class AD799X : public ADCDevice {
 public:
    enum Model { AD7993, AD7994, AD7997, AD7998 };

    AD799X(double reference, Model model, std::shared_ptr<I2CCom> com);
    virtual ~AD799X();

    virtual int32_t readCount();
    virtual int32_t readCount(uint8_t ch);
    virtual void readCount(const std::vector<uint8_t>& chs,
                           std::vector<int32_t>& data);

 private:
    // Model information
    static const std::map<Model, AD799XModelInfo> ModelInfo;

    // Properties of device
    Model m_model;
    uint32_t m_numChannels = 0;

    std::shared_ptr<I2CCom> m_com;
};

#endif  // AD799X_H
