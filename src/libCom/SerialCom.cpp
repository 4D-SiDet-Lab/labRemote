#include "SerialCom.h"

#include <fcntl.h>
#include <sys/file.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#include <bitset>
#include <cerrno>
#include <cstring>
#include <stdexcept>

#include "Logger.h"
#include "ScopeLock.h"

// Register com
#include "ComRegistry.h"
REGISTER_COM(SerialCom)

const std::unordered_map<std::string, SerialCom::BaudRate>
    SerialCom::mapBAUDRATE = {{"B0", SerialCom::BaudRate::Baud0},
                              {"B50", SerialCom::BaudRate::Baud50},
                              {"B75", SerialCom::BaudRate::Baud75},
                              {"B110", SerialCom::BaudRate::Baud110},
                              {"B134", SerialCom::BaudRate::Baud134},
                              {"B150", SerialCom::BaudRate::Baud150},
                              {"B200", SerialCom::BaudRate::Baud200},
                              {"B300", SerialCom::BaudRate::Baud300},
                              {"B600", SerialCom::BaudRate::Baud600},
                              {"B1200", SerialCom::BaudRate::Baud1200},
                              {"B1800", SerialCom::BaudRate::Baud1800},
                              {"B2400", SerialCom::BaudRate::Baud2400},
                              {"B4800", SerialCom::BaudRate::Baud4800},
                              {"B9600", SerialCom::BaudRate::Baud9600},
                              {"B19200", SerialCom::BaudRate::Baud19200},
                              {"B38400", SerialCom::BaudRate::Baud38400},
                              {"B57600", SerialCom::BaudRate::Baud57600},
                              {"B115200", SerialCom::BaudRate::Baud115200},
                              {"B230400", SerialCom::BaudRate::Baud230400},
                              {"B460800", SerialCom::BaudRate::Baud460800},
                              {"B500000", SerialCom::BaudRate::Baud500000},
                              {"B576000", SerialCom::BaudRate::Baud576000},
                              {"B921600", SerialCom::BaudRate::Baud921600},
                              {"B1000000", SerialCom::BaudRate::Baud1000000},
                              {"B1152000", SerialCom::BaudRate::Baud1152000},
                              {"B1500000", SerialCom::BaudRate::Baud1500000},
                              {"B2000000", SerialCom::BaudRate::Baud2000000},
                              {"B2500000", SerialCom::BaudRate::Baud2500000},
                              {"B3000000", SerialCom::BaudRate::Baud3000000},
                              {"B3500000", SerialCom::BaudRate::Baud3500000},
                              {"B4000000", SerialCom::BaudRate::Baud4000000}};

const std::unordered_map<std::string, SerialCom::CharSize>
    SerialCom::mapCHARSIZE = {{"CS5", SerialCom::CharSize::CharSize5},
                              {"CS6", SerialCom::CharSize::CharSize6},
                              {"CS7", SerialCom::CharSize::CharSize7},
                              {"CS8", SerialCom::CharSize::CharSize8}};

SerialCom::SerialCom(const std::string &port, BaudRate baud, bool parityBit,
                     bool twoStopBits, bool flowControl, CharSize charsize)
    : m_port(port),
      m_baudrate(baud),
      m_parityBit(parityBit),
      m_twoStopBits(twoStopBits),
      m_flowControl(flowControl),
      m_charsize(charsize) {}

SerialCom::SerialCom() {}

SerialCom::~SerialCom() {
    if (m_dev != 0) close(m_dev);
}

void SerialCom::setTimeout(float timeout) {
    m_timeout = timeout;

    //
    // Also update the device
    if (m_dev != 0) {
        ScopeLock lock(this);

        if (tcgetattr(m_dev, &m_tty))
            throw std::runtime_error(
                "SerialCom::config -> Could not get tty attributes!");

        m_tty.c_cc[VMIN] = 0;
        m_tty.c_cc[VTIME] = static_cast<uint32_t>(m_timeout / 10 + 0.5);

        if (tcsetattr(m_dev, TCSANOW, &m_tty))
            throw std::runtime_error(
                "SerialCom::config -> Could not set tty attributes!");
    }
}

float SerialCom::getTimeout() {
    if (m_dev == 0) {
        return m_timeout;
    } else {
        ScopeLock lock(this);

        if (tcgetattr(m_dev, &m_tty))
            throw std::runtime_error(
                "SerialCom::config -> Could not get tty attributes!");

        return m_tty.c_cc[VTIME] * 10;
    }
}

void SerialCom::init() {
    if (is_open()) return;

    if (m_port.empty())
        throw std::runtime_error("SerialCom::init requires a device name");

    m_dev = open(m_port.c_str(), O_RDWR | O_NOCTTY);
    if (m_dev < 0)
        throw std::runtime_error("Error opening " + m_port + ": " +
                                 std::strerror(errno));

    config();
    m_good = true;
}

void SerialCom::config() {
    logger(logDEBUG3) << __PRETTY_FUNCTION__;

    logger(logDEBUG3) << "Configuring serial device " << m_port;
    logger(logDEBUG3) << "  Baud Rate: " << static_cast<speed_t>(m_baudrate);
    logger(logDEBUG3) << "  Enable parity bit: " << m_parityBit;
    logger(logDEBUG3) << "  Use two stop bits: " << m_twoStopBits;
    logger(logDEBUG3) << "  Enable hardware flow control: " << m_flowControl;
    logger(logDEBUG3) << "  Character size: "
                      << static_cast<tcflag_t>(m_charsize);

    ScopeLock lock(this);
    if (tcgetattr(m_dev, &m_tty))
        throw std::runtime_error(
            "SerialCom::config -> Could not get tty attributes!");

    m_tty_old = m_tty;

    cfsetospeed(&m_tty, static_cast<speed_t>(m_baudrate));
    cfsetispeed(&m_tty, static_cast<speed_t>(m_baudrate));

    if (m_parityBit)
        m_tty.c_cflag &= PARENB;
    else
        m_tty.c_cflag &= ~PARENB;

    if (m_twoStopBits)
        m_tty.c_cflag &= CSTOPB;
    else
        m_tty.c_cflag &= ~CSTOPB;

    if (m_flowControl)
        m_tty.c_cflag &= CRTSCTS;
    else
        m_tty.c_cflag &= ~CRTSCTS;

    m_tty.c_cflag &= ~CSIZE;
    m_tty.c_cflag |= static_cast<tcflag_t>(m_charsize);
    m_tty.c_cflag |= CREAD | CLOCAL;  // turn on READ & ignore ctrl lines

    cfmakeraw(&m_tty);
    m_tty.c_lflag &= ~(ICANON | ECHO);  // Non-canonical mode, no echo

    // Timeout
    m_tty.c_cc[VMIN] = 0;
    m_tty.c_cc[VTIME] = static_cast<uint32_t>(m_timeout * 10 + 0.5);

    tcflush(m_dev, TCIFLUSH);  // Empty buffers

    if (tcsetattr(m_dev, TCSANOW, &m_tty))
        std::runtime_error(
            "SerialCom::config -> Could not set tty attributes!");
}

void SerialCom::flush() {
    if (tcflush(m_dev, TCIFLUSH) < 0)
        throw std::runtime_error("Error flushing for " + m_port + ": " +
                                 std::strerror(errno));
}

void SerialCom::setDTR(bool on) {
    int controlbits = TIOCM_DTR;
    if (ioctl(m_dev, (on ? TIOCMBIS : TIOCMBIC), &controlbits) < 0)
        throw std::runtime_error("Error setting control bits for " + m_port +
                                 ": " + std::strerror(errno));
}

void SerialCom::send(const std::string &buf, bool critical) {
    if (critical && !m_interlock.empty()) {
        std::string path = m_interlock;
        int fd = open(path.c_str(), O_RDWR, 0666);
        std::cout << "Checking if critical file is locked\r\n";
        //std::cout << flock(fd, LOCK_SH | LOCK_NB);
        if (flock(fd, LOCK_SH | LOCK_NB) == 0) {
            std::cout << "Interlock is currently active. Please inspect the testing apparatus \r\n";
            flock(fd, LOCK_UN);
            close(fd);
            exit(EXIT_FAILURE);
        } else {
            flock(fd, LOCK_UN);
            close(fd);
        }
    }
    ScopeLock lock(this);
    int n_write = ::write(m_dev, buf.c_str(), buf.size());

    if (n_write < 0)
        throw std::runtime_error("Error writing to " + m_port + ": " +
                                 std::strerror(errno));
}

void SerialCom::send(char *buf, size_t length, bool critical) {
    if (critical && !m_interlock.empty()) {
        std::string path = m_interlock;
        int fd = open(path.c_str(), O_RDWR, 0666);
        std::cout << "Checking if critical file is locked\r\n";
        if (flock(fd, LOCK_SH | LOCK_NB) == 0) {
            std::cout << "Interlock is currently active. Please inspect the testing apparatus \r\n";
            flock(fd, LOCK_UN);
            close(fd);
            exit(EXIT_FAILURE);
        } else {
            flock(fd, LOCK_UN);
            close(fd);
        }
    }
    ScopeLock lock(this);
    int n_write = ::write(m_dev, buf, length);

    if (n_write < 0)
        throw std::runtime_error("Error writing to " + m_port + ": " +
                                 std::strerror(errno));
}

std::string SerialCom::receive() {
    ScopeLock lock(this);
    int n_read = ::read(m_dev, m_tmpbuf, MAX_READ);

    if (n_read >= 0) {
        std::string response = std::string(m_tmpbuf, n_read);

        // Convert response if communication uses charsize different from 8
        if (m_charsize != mapCHARSIZE.at("CS8")) {
            std::string decoded_response;
            for (size_t i = 0; i < response.length(); i++) {
                unsigned char original =
                    static_cast<unsigned char>(response[i]);
                unsigned char fixed;
                if (m_charsize == mapCHARSIZE.at("CS7"))
                    fixed = original & 0x7F;
                else if (m_charsize == mapCHARSIZE.at("CS6"))
                    fixed = original & 0x6F;
                else if (m_charsize == mapCHARSIZE.at("CS5"))
                    fixed = original & 0x5F;
                else
                    throw std::runtime_error(
                        "CharSize not recognized! Unable to decode response");
                decoded_response.push_back(fixed);
            }
            response = decoded_response;
        }
        return response;
    } else
        throw std::runtime_error("Error reading from " + m_port + ": " +
                                 std::strerror(errno));
}

uint32_t SerialCom::receive(char *buf, size_t length) {
    ScopeLock lock(this);
    int n_read = ::read(m_dev, buf, length);

    if (n_read < 0)
        throw std::runtime_error("Error reading from " + m_port + ": " +
                                 std::strerror(errno));

    return n_read;
}

std::string SerialCom::sendreceive(const std::string &cmd, bool critical) {
    ScopeLock lock(this);

    send(cmd, critical);
    std::string ret = receive();

    return ret;
}

void SerialCom::sendreceive(char *wbuf, size_t wlength, char *rbuf,
                            size_t rlength, bool critical) {
    ScopeLock lock(this);

    send(wbuf, wlength, critical);
    receive(rbuf, rlength);
}

void SerialCom::lock() {
    flock(m_dev, LOCK_EX);
    m_lock_counter++;
}

void SerialCom::unlock() {
    if (m_lock_counter == 0) return;  // No lock exists

    m_lock_counter--;
    if (m_lock_counter == 0) flock(m_dev, LOCK_UN);
}

void SerialCom::setConfiguration(const nlohmann::json &config) {
    for (const auto &kv : config.items()) {
        if (kv.key() == "port") {
            m_port = kv.value();
        } else if (kv.key() == "baudrate") {
            if (mapBAUDRATE.count(kv.value()) == 1)
                m_baudrate = mapBAUDRATE.at(kv.value());
            else
                throw std::runtime_error(
                    "SerialCom::setConfiguration saw invalid baudrate value " +
                    kv.value().get<std::string>());
        } else if (kv.key() == "parityBit") {
            m_parityBit = kv.value();
        } else if (kv.key() == "twoStopBits") {
            m_twoStopBits = kv.value();
        } else if (kv.key() == "flowControl") {
            m_flowControl = kv.value();
        } else if (kv.key() == "charsize") {
            if (mapCHARSIZE.count(kv.value()) == 1)
                m_charsize = mapCHARSIZE.at(kv.value());
            else
                throw std::runtime_error(
                    "SerialCom::setConfiguration saw invalid charsize value " +
                    kv.value().get<std::string>());
        } else if (kv.key() == "timeout") {
            m_timeout = kv.value();
        }
    }
}
