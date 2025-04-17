#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "csapp.h"
#include "message.h"
#include "connection.h"
#include "client_util.h"

int main(int argc, char **argv) {
  if (argc != 5) {
    std::cerr << "Usage: ./receiver [server_address] [port] [username] [room]\n";
    return 1;
  }

  std::string server_hostname = argv[1];
  int server_port = std::stoi(argv[2]);
  std::string username = argv[3];
  std::string room_name = argv[4];

  Connection conn;

  // TODO: connect to server
  conn.connect(server_hostname, server_port);
  if (!conn.is_open()) {
    return 1;
  }

  Message resp;

  // TODO: send rlogin and join messages (expect a response from
  //       the  server for each one)
  if (!conn.send({TAG_RLOGIN, username}) || !conn.receive(resp) || resp.tag == TAG_ERR) {
    std::cerr << resp.data << std::endl;
    return 1;
  }

  // Send rlogin
  if (!conn.send({TAG_JOIN, room_name}) || !conn.receive(resp) || resp.tag == TAG_ERR) {
    std::cerr << resp.data << std::endl;
    return 1;
  }

  // TODO: loop waiting for messages from server
  //       (which should be tagged with TAG_DELIVERY)
  Message msg;
  while (conn.receive(msg)) {
    if (msg.tag == TAG_DELIVERY) {
      // parse room:sender:message_text
      size_t p1 = msg.data.find(':');
      size_t p2 = msg.data.find(':', p1 + 1);
      std::string sender = msg.data.substr(p1 + 1, p2 - p1 - 1);
      std::string text = msg.data.substr(p2 + 1);
      std::cout << sender << ": " << text << std::endl;
    } else if (msg.tag == TAG_ERR) {
      std::cerr << msg.data << std::endl;
    }
  }

  return 0;
}