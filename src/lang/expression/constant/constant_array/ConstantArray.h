#pragma once

#include <string>

#include "src/lang/expression/constant/ConstantBase.hpp"
#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


// a text in quotes, the same as const arr_t char_t
// it does not have a name so the constant owns the array
class ConstantArray: public ConstantBase<SemanticArrayBase*> {
private:
    // not stopping at the first zero as getText does
    std::string getWholeText() const;

public:
    ConstantArray(const std::string& text);
    ConstantArray(const ConstantArray& other) = delete;
    ConstantArray& operator = (const ConstantArray& other) = delete;
    ~ConstantArray() override;

    SemanticArrayBase* evaluate(SemanticCallStack& stack) const override;
    void compile(CodeGenerator& generator) const override;
    void write(std::ostream& os) const override;
    ExpressionBase* clone() const override;
    ConstantType getConstantType() const override;
};
