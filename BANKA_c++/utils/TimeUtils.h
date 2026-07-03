#ifndef TIMEUTILS_H
#define TIMEUTILS_H

#include <string>
#include <ctime>

class TimeUtils {
public:
    static std::string formatTime(std::time_t timestamp);
};

#endif