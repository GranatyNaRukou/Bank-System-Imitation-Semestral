#include "TimeUtils.h"
#include <iomanip>
#include <sstream>

std::string TimeUtils::formatTime(std::time_t timestamp) {

    std::tm* timeInfo = std::localtime(&timestamp);

    std::stringstream ss;

    ss << std::put_time(timeInfo, "%d.%m.%Y %H:%M:%S");

    return ss.str();
}