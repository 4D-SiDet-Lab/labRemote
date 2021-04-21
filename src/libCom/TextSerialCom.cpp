#include "TextSerialCom.h"

#include <fcntl.h>
#include <termios.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <stdexcept>

#include "Logger.h"
#include "ScopeLock.h"

// Register com
#include "ComRegistry.h"
REGISTER_COM(TextSerialCom)

TextSerialCom::TextSerialCom(const std::string& port, SerialCom::BaudRate baud,
                             bool parityBit, bool twoStopBits, bool flowControl,
                             SerialCom::CharSize charsize)
    : SerialCom(port, baud, parityBit, twoStopBits, flowControl, charsize) {}

TextSerialCom::TextSerialCom() : SerialCom() {}

void TextSerialCom::setTermination(const std::string& termination) {
    m_termination = termination;
}

std::string TextSerialCom::termination() const { return m_termination; }

void TextSerialCom::setConfiguration(const nlohmann::json& config) {
    SerialCom::setConfiguration(config);

    for (const auto& kv : config.items()) {
        if (kv.key() == "termination") {
            m_termination = kv.value();
        }
    }
}

void TextSerialCom::send(const std::string& buf) {
    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Sending: " << buf;
    SerialCom::send(buf + m_termination);
}

void TextSerialCom::send(char* buf, size_t length) {
    send(std::string(buf, length));
}

std::string TextSerialCom::receive() {
    ScopeLock lock(this);

    std::string buf;
    std::string newbuf;
    do {
        newbuf = SerialCom::receive();
        if (newbuf.size() == 0)
            throw std::runtime_error(
                "TextSerialCom: Read timeout reached without seeing "
                "termination.");
        buf += newbuf;
    } while (buf.size() < m_termination.size() ||
             buf.substr(buf.size() - m_termination.size()) != m_termination);

    // rstrip termination
    buf = buf.substr(0, buf.size() - m_termination.size());

    logger(logDEBUG2) << __PRETTY_FUNCTION__ << " -> Received: " << buf;

    return buf;
}

uint32_t TextSerialCom::receive(char* buf, size_t length) {
    ScopeLock lock(this);

    uint32_t n_read = 0;
    uint32_t tmp_n_read = 0;
    do {
        tmp_n_read = SerialCom::receive(buf + n_read, length - n_read);
        if (tmp_n_read == 0)
            throw std::runtime_error(
                "TextSerialCom: Read timeout reached without seeing "
                "termination.");
        n_read += tmp_n_read;
    } while (n_read < m_termination.size() ||
             strncmp(buf + n_read - m_termination.size(), m_termination.c_str(),
                     m_termination.size()) != 0);

    // rstrip new lines from end
    n_read -= m_termination.size();

    return n_read;
}
