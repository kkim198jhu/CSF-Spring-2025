#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "csapp.h"
#include "message.h"
#include "connection.h"
#include "client_util.h"

int main(int argc, char **argv) {
  if (argc != 4) {
    std::cerr << "Usage: ./sender [server_address] [port] [username]\n";
    return 1;
  }

  std::string server_hostname;
  int server_port;
  std::string username;

  server_hostname = argv[1];
  server_port = std::stoi(argv[2]);
  username = argv[3];

  // TODO: connect to server
  Connection conn;
  conn.connect(server_hostname, server_port);
  if (!conn.is_open()) {
    return 1;
  }

  // TODO: send slogin message
  Message slogin_msg(TAG_SLOGIN, username);
  if (!conn.send(slogin_msg)) {
    return 1;
  }

  // TODO: loop reading commands from user, sending messages to
  //       server as appropriate
  Message msg;
  Message response;
  while (true) {
    std::cout << "> ";
    std::string line;
    if (!std::getline(std::cin, line)) {
      break;
    }
    if (line.compare(0, 6, "/join ") == 0) {
      msg = Message(TAG_JOIN, line.substr(6)); // get room name
    } else if (line.compare(0, 6, "/leave") == 0) {
      msg = Message(TAG_LEAVE, "");
    } else if (line.compare(0, 5, "/quit") == 0) {
      msg = Message(TAG_QUIT, "");
      conn.send(msg); // send message and break out of loop
      break;
    } else {
      msg = Message(TAG_SENDALL, line); // message to be sent to room
    }

    if (!conn.send(msg)) {
      break;
    }
  } 

  conn.close();
  return 0;
}
