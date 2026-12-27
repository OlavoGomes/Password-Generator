/*!
 * \file run_opts.hpp.
 * File containing the header for the RunningOptions class.
 * class that contains the programs running options obtained via terminal arguments.
 * contains functions to check its options and validate the teminal arguments, plus printing the programs usage guide if required.
 *
 * \author Cauã B. Balduino and Olavo Gomes.
 * \date October, 1st.
 */

#ifndef RUNOPTS_HPP
#define RUNOPTS_HPP

#include <cstdlib>
#include <string>
#include <optional>
#include <map>

/*!
 * Stores the progrmas running options.
 * Contains the length, character groups and special options for the passgen program.
 * Contains functions to validate arguments adjusting its options based on those arguments, check the length options and check the groups and specific options.
 */
class RunningOptions{
  //password length
  size_t length{ 7 };
  //dictionary map that relates arguments with their status(on or off)
  std::map<std::string, bool> opts{{"force", false}, {"lower", false}, {"upper", false}, {"digits", false}, {"logograms", false}, {"punctuation", false}, {"quotes", false}, {"slashes", false}, {"math", false}, {"braces", false}, {"verbose", false}, {"help", false}};
  //dictionary map that relates abreviated versions with their arguments
  std::map <char, std::string> abrev{{'f', "force"}, {'l', "lower"}, {'u', "upper"}, {'d', "digits"}, {'o', "logograms"}, {'p', "punctuation"}, {'q', "quotes"}, {'s', "slashes"}, {'m', "math"}, {'b', "braces"}, {'v', "verbose"}, {'h', "help"}};
  //default password flag
  bool lower_default{true};
  //error mesaage for the usage function
  std::string errorMsg{""};

  std::optional<int> validate_number(const std::string &str_num);

  void usage();

  public:
  
  /*!
   * Validates the given arguments and adjusts the running options based on those arguments.
   *
   * \param argc Size of the arguments vector.
   * \param argv A vector containing the arguments.
   */
  void validate_arguments(int argc, char* argv[]);

  /*!
   * Returns the password length option.
   */
  size_t get_length();

  /*!
   * Returns a dictionary map with the options names and their status (true or false).
   */
  std::map<std::string, bool> get_options();

};

#endif
