
#include "createPassword.hpp"
#include "bag.cpp"
#include "run_opts.cpp"
#include <cmath>
/*!
   * A function that receives a string and returns the number of distinct characters in it.
   *
   * \param password String that will be verified
   * \return The number of distinct characters in the string
   */
int Variability(std::string passsword){
  if(passsword.size()==1){
    return 1;
  }

  int unique{1};
  bool equal{false};
  for(int i{1}; i<passsword.size() ; i++){
    equal=false;
    for(int k{i-1}; k>-1 ; k--){
      if(passsword[i]==passsword[k]){
        equal = true;
        break;
      }
    }
    if(!equal){
      unique++;
    }
  }

  return unique;
}

/*!
   * A function that receives the length of the password and the number of characters that can be used in it and returns the password's entropy.
   *
   * \param length The length of the password.
   * \param qChar The number of characters that can be used in the password.
   * \return The entropy of the password in bits.
   */
int entropy(int length , int  qChar){
  return length * std::log2(qChar);
}

/*!
   * A function that receives the entropy of a password in bits and returns its quality level.
   *
   * \param entropy The entropy of the password in bits.
   * \return The quality level of the password.
   */
std::string quality(int entropy){
  if(entropy<26){
    return "Very Weak";
  }
  if(entropy<46 && entropy>25){
    return "Weak";
  }
  if(entropy<81 && entropy>45){
    return "Good";
  }
  if(entropy<101 && entropy>80){
    return "Strong";
  }
  if(entropy<121 && entropy>100){
    return "Very Strong";
  }
  if(entropy>120 ){
    return "Excellent";
  }
  return "erro";
}

void p::createPassword(RunningOptions runOpt){
  //variable refering to the options
  auto optMap = runOpt.get_options();
  int qChar{0};
  //checks if there has been an error or user asked for usage
  if(not optMap["help"]){
    //map linking groups to a string containing their respective characters
    std::map <std::string, std::string> groups{{"lower", "abcdefghijklmnopqrstuvwxyz"}, {"upper", "ABCDEFGHIJKLMNOPQRSTUVWXYZ"}, {"digits", "1234567890"}, {"logograms", "#$%&@^`~"}, {"punctuation", ".,;:"}, {"quotes", "'\""}, {"slashes", "\\/|_-"}, {"math", "*+!?="}, {"braces", "([{}])"}};
    //vector of group bags used to create the bag of group bags
    std::vector<Bag<char>> bags;
    //runs through the options map crating a group bag for each group option active
    for(auto [name, on] : optMap){
      if(on){
        if(name != "force" and name != "verbose" and name != "help"){
	  //vector created of the group strings gathered through the map
	  std::vector<char> g(groups[name].begin(), groups[name].end());
          qChar +=g.size();
	  //creates the bag and adds it to the bags vector
          Bag b(g);
          bags.push_back(b);
        }
      }
    }

    //assigns the password length based on the force argument
    int length = runOpt.get_length();
    if(not optMap["force"] and length < bags.size()){
      length = bags.size();
    }
    //creates the bag of group bags and resets the bags vector
    Bag groupBag(bags);
    bags.erase(bags.begin(), bags.end());

    std::string password{""};

    //creates the password based on its size
    while(password.size() < length){
      //randomly choses the group being added to the password
      auto group{groupBag.remove()};
      //checks if there was a group taken of the bag
      if(group != std::nullopt){
	//radomly choses a character in the group bag to add to the password
        auto character = group.value().remove();
	//checks if the group bag was empty reseting it if so
        if(character == std::nullopt){
          group.value().resetBag();
          character = group.value().remove();
        }
	//ads character to the password and adds removed group bag to the bags vector
        password += character.value();
        bags.push_back(group.value());
      //if no group was taken of the bag of group bags resets it based on the bags vector
      }else{
        Bag aux(bags);
        groupBag = aux;
        bags.erase(bags.begin(), bags.end());
      }
    }
    
    if(optMap["verbose"]){
      std::cout<<"-- Welcome to passgen v 1.0, © UFRN --\n"<<"\n";
      std::cout<<">>> The generated password is: \n"<<password<<"\n";
      std::cout<<">>> Variability (distinct characters in the password) is: "<< Variability(password)<<"\n";
      std::cout<<"Password quality: "<<quality( entropy(length , qChar) )<<"\n";
      std::cout<<"Entropy: "<<entropy(length , qChar )<<" bits.\n";
    }
    else{
      std::cout << password << "\n";
    }
    
  }

}
