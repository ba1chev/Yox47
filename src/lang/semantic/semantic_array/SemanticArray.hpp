#pragma once

#include <stdexcept>
#include <type_traits>

#include "src/lang/semantic/semantic_array/SemanticArrayBase.h"


// the elements die together with the variable if it owns them
template <class T>
class SemanticArray: public SemanticArrayBase {
private:
    T* elements = nullptr;
    size_t size = 0;
    // false if the elements are a part of a structure
    bool isOwner = true;

public:
    // all elements are zero at the start
    SemanticArray(const size_t size, const bool isOwner = true);
    ~SemanticArray() override;

    const T& getElement(const size_t index) const;
    void setElement(const size_t index, const T& element);
    size_t getSize() const override;
    void setAddress(char* address) override;
    std::string getText() const override;
};

template <class T>
SemanticArray<T>::SemanticArray(const size_t size, const bool isOwner):
    SemanticArrayBase() {
    if (size == 0) {
        throw std::runtime_error("An array must have at least one element");
    }
    if (isOwner) {
        this->elements = new T[size]();
    }
    this->size = size;
    this->isOwner = isOwner;
}

template <class T>
SemanticArray<T>::~SemanticArray() {
    if (this->isOwner) {
        delete[] this->elements;
    }
}

template <class T>
const T& SemanticArray<T>::getElement(const size_t index) const {
    checkIndex(index, this->size);
    return this->elements[index];
}

template <class T>
void SemanticArray<T>::setElement(const size_t index, const T& element) {
    checkIndex(index, this->size);
    this->elements[index] = element;
}

template <class T>
size_t SemanticArray<T>::getSize() const {
    return this->size;
}

template <class T>
void SemanticArray<T>::setAddress(char* address) {
    if (this->isOwner) {
        throw std::runtime_error("The array has its own elements");
    }
    this->elements = reinterpret_cast<T*>(address);
}

template <class T>
std::string SemanticArray<T>::getText() const {
    if constexpr (std::is_same<T, char>::value) {
        // the text can be shorter than the array
        std::string text = "";
        for (size_t i = 0; i < this->size && this->elements[i] != '\0'; i++) {
            text += this->elements[i];
        }
        return text;
    } else {
        return SemanticArrayBase::getText();
    }
}
