#include "ICom.h"

#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>

#include <iostream>

#include "Logger.h"

ICom::ICom() {}

bool ICom::is_open() { return m_good; }

void ICom::setInterlock(std::string file) { m_interlock = file; }

void ICom::checkInterlock(bool critical) {
    // Only check interlock file if critical value is set to True and interlock
    // file is configured
    if (critical && !m_interlock.empty()) {
        std::string path = m_interlock;
        int fd = open(path.c_str(), O_RDWR, 0666);
        logger(logDEBUG) << "Checking if interlock is on lockdown";
        // Check if file is open, if it is, don't send any commands
        if (flock(fd, LOCK_SH | LOCK_NB) == 0) {
            // Open file behavior
            logger(logERROR) << "Interlock is currently active. Please inspect "
                                "the testing apparatus";
            flock(fd, LOCK_UN);
            close(fd);
            exit(EXIT_FAILURE);
        } else {
            // Lock file behavior
            logger(logDEBUG)
                << "Interlock is not on lockdown, proceeding with send command";
            close(fd);
        }
    }
}
