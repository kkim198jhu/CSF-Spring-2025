#include <sstream>
#include <cctype>
#include <cassert>
#include "csapp.h"
#include "message.h"
#include "connection.h"

Connection::Connection()
  : m_fd(-1)
  , m_last_result(SUCCESS) {
}

Connection::Connection(int fd)
  : m_fd(fd)
  , m_last_result(SUCCESS) {
  // TODO: call rio_readinitb to initialize the rio_t object
  rio_readinitb(&m_fdbuf, fd);
}

void Connection::connect(const std::string &hostname, int port) {
  // TODO: call open_clientfd to connect to the server
  // TODO: call rio_readinitb to initialize the rio_t object
  int fd = open_clientfd(hostname.c_str(), std::to_string(port).c_str());
  if (fd < 0) { // not valid
    m_last_result = EOF_OR_ERROR;
    m_fd = -1;
    return;
  }
  m_fd = fd;
  rio_readinitb(&m_fdbuf, fd);
  m_last_result = SUCCESS;
}

Connection::~Connection() {
  // TODO: close the socket if it is open
  if (is_open()) { // check if its open
    close();
  }
}

bool Connection::is_open() const {
  // TODO: return true if the connection is open
  if (m_fd < 0) {
    return false;
  }
  return true;
}

void Connection::close() {
  // TODO: close the connection if it is open
  if (is_open()){
    Close(m_fd);
    m_fd = -1; // mark it closed
  }
}

bool Connection::send(const Message &msg) {
  // TODO: send a message
  // return true if successful, false if not
  // make sure that m_last_result is set appropriately
  std::ostringstream oss;
  oss << msg.tag << "\n" << msg.data << "\n";
  std::string msg_str = oss.str();

  if (msg_str.length() > Message::MAX_LEN) { // check if message is within length
    m_last_result = INVALID_MSG;
    return false;
  }

  if (rio_writen(m_fd, msg_str.c_str(), msg_str.size()) != (ssize_t)msg_str.size()) { // check if eturn value equals the number of bytes I asked to send
    m_last_result = EOF_OR_ERROR;
    return false;
  }

  m_last_result = SUCCESS;
  return true;
}

bool Connection::receive(Message &msg) {
  // TODO: receive a message, storing its tag and data in msg
  // return true if successful, false if not
  // make sure that m_last_result is set appropriately
  char tag_buf[Message::MAX_LEN];
  char data_buf[Message::MAX_LEN];

  if (rio_readlineb(&m_fdbuf, tag_buf, Message::MAX_LEN) <= 0) { // try reading the tag line
    m_last_result = EOF_OR_ERROR;
    return false;
  }

  if (rio_readlineb(&m_fdbuf, data_buf, Message::MAX_LEN) <= 0) {  // try reading the data line
    m_last_result = EOF_OR_ERROR;
    return false;
  }

  // remove trailing newline from both lines
  std::string tag(tag_buf);
  std::string data(data_buf);

  if (!tag.empty() && tag.back() == '\n') {
    tag.pop_back();
  }
  if (!data.empty() && data.back() == '\n') {
    data.pop_back();
  }

  msg.tag = tag;
  msg.data = data;
  m_last_result = SUCCESS;
  return true;
}
