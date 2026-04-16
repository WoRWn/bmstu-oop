#ifndef BASE_ERROR_H
#define BASE_ERROR_H

#include <time.h>
#include <string>
#include <exception>


using str = std::string;

class BaseError : public std::exception
{
public:
    BaseError(str file_name, str class_name, str method_name, int line, str message = "Error!")
    {
        const auto _time = time(nullptr);
        tm *time_info = localtime(&_time);
        str time_str = asctime(time_info);
        time_str.pop_back();

        error_info = "\nTime: " + time_str +
                    "\nFile: " + file_name +
                    "\nClass: " + class_name +
                    "\nMethod: " + method_name +
                    "\nLine: " + std::to_string(line) + 
                    "\nInfo: " + message;
    }

    const char *what() const noexcept override
    {
        return error_info.c_str();
    }

protected:
    str error_info;
};

#endif
