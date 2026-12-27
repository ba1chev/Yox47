#pragma once

#include <string>


// not a template so parameters of different
// types can be stored in the same vector
class ParameterBase {
public:
    virtual const std::string getParameterName() const = 0;
    virtual bool getIsConstant() const = 0;
    virtual ParameterBase* clone() const = 0;
    virtual ~ParameterBase() = default;
};
