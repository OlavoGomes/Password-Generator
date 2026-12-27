/*!
 * \file PasswordSet.cpp.
 * File that contains the implementation for the PasswordSet class in PasswordSet.hpp.
 *
 * \author Cauã B. Balduino and Olavo Gomes.
 * \date October, 2nd.
 */
#include "bag.hpp"

template <typename T>
Bag<T>::Bag(std::vector<T> characters) {
  bag = characters;
  keepBag = characters;
};

template <typename T>
Bag<T>::Bag() {
  std::vector<T> vazio;
  bag = vazio;
  keepBag = vazio;
}

template <typename T>
std::optional<T> Bag<T>::remove() {
  if (bag.empty()) {
    return {};
  }
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<size_t> distrib(0, bag.size() - 1);

  size_t randomElement = distrib(gen);

  T element{ bag[randomElement] };

  bag.erase(bag.begin() + randomElement);

  return element;
};

template <typename T>
void Bag<T>::resetBag() {
  bag = keepBag;
};
