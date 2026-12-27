#pragma once

#include <stdexcept>
#include <type_traits>

#include "src/semantic/semantic_array/SemanticArrayBase.h"


// owning the elements, so they die together with the variable
template <class T>
class SemanticArray: public SemanticArrayBase {
private:
    T* elements = nullptr;
    size_t size = 0;

    void checkIndex(const size_t index) const;

public:
    // all elements are zero at the start
    SemanticArray(const size_t size);
    ~SemanticArray() override;

    const T& getElement(const size_t index) const;
    void setElement(const size_t index, const T& element);
    size_t getSize() const override;
    std::string getText() const override;
};

template <class T>
SemanticArray<T>::SemanticArray(const size_t size):
    SemanticArrayBase() {
    if (size == 0) {
        throw std::runtime_error("An array must have at least one element");
    }
    this->elements = new T[size]();
    this->size = size;
}

template <class T>
SemanticArray<T>::~SemanticArray() {
    delete[] this->elements;
}

template <class T>
void SemanticArray<T>::checkIndex(const size_t index) const {
    if (index >= this->size) {
        throw std::runtime_error("The index is outside of the array with size " +
            std::to_string(this->size));
    }
}

template <class T>
const T& SemanticArray<T>::getElement(const size_t index) const {
    this->checkIndex(index);
    return this->elements[index];
}

template <class T>
void SemanticArray<T>::setElement(const size_t index, const T& element) {
    this->checkIndex(index);
    this->elements[index] = element;
}

template <class T>
size_t SemanticArray<T>::getSize() const {
    return this->size;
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
