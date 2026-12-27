#include "createPassword.cpp"

int main(int argc, char* argv[]){

  RunningOptions ro;

  ro.validate_arguments(argc , argv);

  p::createPassword(ro);

  return 0;

}
