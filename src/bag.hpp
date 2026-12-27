/*!
 * \file PasswordSet.hpp.
 * File containing the header for the Bag class.
 * class that stores the characters not yet used in the password.
 * Contains functions to remove a random character from the bag and to reset the bag.
 *
 * \author Cauã B. Balduino and Olavo Gomes.
 * \date October, 2nd.
 */

#ifndef PASSWORDSET_HPP
#define PASSWORDSET_HPP
#include <algorithm>
#include <optional>
#include <random>
#include <vector>
/*!
 * Stores the characters not yet used in the password
 * Contains functions to remove a random character from the bag and to reset the bag
 */
template <typename T>
class Bag {
public:
  std::vector<T> bag;
  std::vector<T> keepBag;

  /*
   * Default constructor that initializes an empty bag.
   */
  Bag();
  /*!
   * Constructor that initializes the bag with elements from a vector.
   *
   * \param characters Vector containing all the characters to be used in the password.
   */
  Bag(std::vector<T> characters);

  /*!
   * Removes one random character of the bag and returns it.
   *
   * \return This function returns the removed element or null if the bag is empty.
   */
  std::optional<T> remove();

  /*
   * This function resets the bag to its original version with all the elements that it had before.
   */
  void resetBag();
};

#endif
