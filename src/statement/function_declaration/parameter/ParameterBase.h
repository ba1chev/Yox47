#pragma once

#include <string>


class ParameterBase {
public:
    virtual const std::string getParameterName() const = 0;
    virtual bool getIsConstant() const = 0;
    virtual ParameterBase* clone() const = 0;
    virtual ~ParameterBase() = default;
};
