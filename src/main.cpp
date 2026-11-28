#include <iostream>

int main(int argc, char *argv[]) {
  if (argc == 3 &&
      std::string(argv[1]) == "--mode" &&
      std::string(argv[2]) == "evaluate") {

    return 0;
  }

  return 1;
}
