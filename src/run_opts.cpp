/*!
 * \file run_opts.cpp.
 * File that contains the implementation for the RunningOptions class in run_opts.hpp.
 *
 * \author Cauã B. Balduino and Olavo Gomes.
 * \date October, 1st.
 */

#include "run_opts.hpp"
#include <iostream>

std::optional<int> RunningOptions::validate_number(const std::string &str_num){
  int num;

  //try and catch to search for std::stoi errors giving "not a number" error
  try{
    num = std::stoi(str_num);
  }catch(std::invalid_argument const& ex){
    errorMsg = errorMsg + "### error occurred, \"" + str_num + "\" is not a number, a number is required after the --len argument\n";
    return {};
  }catch(std::out_of_range const& ex){
    errorMsg = errorMsg + "### error occurred, \"" + str_num + "\" is not a number, a number is required after the --len argument\n";
    return {};
  }

  //checks if number is positive meaning its valid for the password giving not valid number otherwise
  if(num <= 0){
    errorMsg = errorMsg + "### error occurred, \"" + str_num + " is not a valid number for the --len argument, check the restrictions for --length N\n";
    return {};
  }

  //returns number when valid
  return num;
}

void RunningOptions::usage(){
  opts["help"] = true;
  if(errorMsg == ""){
    std::cout << "========== Welcome to the passgen password generator ==========\n\n";
  }else{
    std::cout << "===============================================================\n\n";
    std::cerr << errorMsg << "\n";
  }
  std::cout << "This program generates a random password as secure as possible\n";
  std::cout << "Usage: passgen [<Options>]\n";
  std::cout << "  --len N            Defines the password size (default is 7)\n";
  std::cout << "  -f, --force        Forces the password to preserve the requested length\n                     even if the amount of groups selected is higher than the requested length\n";
  std::cout << "  -l, --lower        Adds the [a-z] group to the characters selection\n";
  std::cout << "  -u, --upper        Adds the [A-Z] group to the characters selection\n";
  std::cout << "  -d, --digits       Adds the [0-9] group to the characters selection\n";
  std::cout << "  -o, --logograms    Adds the [# $ % & @ ^ ` ~] group to the characters selection\n";
  std::cout << "  -p, --punctuation  Adds the [. , ; :] group to the characters selection\n";
  std::cout << "  -q, --quotes       Adds the [' \"] group to the characters selection\n";
  std::cout << "  -s, --slashes      Adds the [/ \\ | _ -] group to the characters selection\n";
  std::cout << "  -m, --math         Adds the [* + ! ? =] group to the characters selection\n";
  std::cout << "  -b, --braces       Adds the [( [ { ) ] }] group to the characters selection\n";
  std::cout << "  -a, --all-groups   Adds the all above groups to the characters selection\n";
  std::cout << "  -v, --verbose      Prints extra information beides the password\n";
  std::cout << "  -h, --help         Prints this usage guide\n\n";
  std::cout << "===============================================================\n\n";
}

void RunningOptions::validate_arguments(int argc, char* argv[]){
  //loops through the arguments in argv to validate them
  for(int i{1}; i < argc; i++){
    auto argument = std::string(argv[i]);
    //condition for len argument
    if(argument == "--len"){
      //tests if len is the last argument causing an error
      if((i+1) == argc){
        errorMsg = errorMsg + "### error occurred, missing number after --len argument\n";
      }else{
	//checks the next argument calling the validate_number function
	i++;
	auto num = validate_number(argv[i]);
	//checks if an error occured in the number validation, if not assign the length as expected
        if(num != std::nullopt){
          length = num.value();
	}
      }
    //specific test for all groups argument to avoid an extra argument on the map
    }else if(argument == "--all-groups"){
      //loops through the map's arguments turning all group arguments to true
      for(auto &[arg, b] : opts){
	if(arg != "force" and arg != "verbose" and arg != "help"){
	  b = true; 
	}
      }
    //for all other extended version arguments(arguments containing --), checks if after removing the "--" the argument string is in the map
    }else if(opts.find(argument.substr(2)) != opts.end()){
      //turns the found argument to true
      opts.find(argument.substr(2))->second = true;
      //checks if it found a group argument turning off the flag for a default password
      if(argument.substr(2) != "force" and argument.substr(2) != "verbose" and argument.substr(2) != "help"){
        lower_default = false;
      }
    //test for abreviated versions of arguments(- with a letter)
    }else if(argument[0] == '-'){
      //checks error for missing letters after "-"
      if(argument.size() == 1){
        errorMsg = errorMsg + "### error occurred, missing letters after - for abreviated arguments\n";
      //checks if it is a wrong extended argument
      }else if(argument[1] == '-'){
        errorMsg = errorMsg + "### error occurred, \"" + argument + "\" is not a recognized argument for this program\n";
      }else{
	//loops through the argument's letters
	for(int i = 1; i < argument.size(); i++){
	  //searches for abreviated letter in the abrev map
	  if(abrev.find(argument[i]) != abrev.end()){
	    //searches for the argument in the opts map based on the argument from the abrev map turning it true
	    opts.find(abrev.find(argument[i])->second)->second = true;
	    //turns of default flag if needed
	    if(argument[i] != 'f' and argument[i] != 'v' and argument[i] != 'h'){
              lower_default = false;
	    }
	  //specific case for abreviated version of all groups argument, works the same as the extended version
	  }else if(argument[i] == 'a'){
            for(auto &[arg, value] : opts){
	      if(arg != "force" and arg != "verbose" and arg != "help"){
	        value = true; 
	      }
	    }
	  //abreviated argument not recognized
	  }else{
            errorMsg = errorMsg + "### error occurred, \"" + argument[i] + "\" in \"" + argument + "\" is not a recognized letter abriviation for this programs arguments\n";
	  }
	}
      }
    //argument not recognized
    }else{
      errorMsg = errorMsg + "### error occurred, \"" + argument + "\" is not a recognized argument for this program\n";
    }
  }

  //based on default flag turns lower group on
  if(lower_default){
    opts["lower"] = true;
  }

  //if errors occured or the user asks for it print usage
  if(opts["help"] or (errorMsg != "")){
    usage();
  }
}

size_t RunningOptions::get_length(){
  return length;
}

std::map<std::string, bool> RunningOptions::get_options(){
  return opts;  
}
