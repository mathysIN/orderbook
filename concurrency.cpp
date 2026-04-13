#include <thread>
#include <iostream>

void hello() {
  std::cout<< "Hello thread\n";

}

int main() {
  std::thread hello_thread(hello);
  if(hello_thread.joinable()) {
    std::cout<< "Detaching thread...\n";
    hello_thread.detach();
  }
  else {
    std::cout<< "Cannot join thread\n";
  }
  return 0;
}
