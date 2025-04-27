Sample README.txt
Bella:
    Connection.cpp
    Sender.cpp
    Room.cpp
    Queue.cpp
Kyle:
    Receiver.cpp
    Server.cpp
    Report


Eventually your report about how you implemented thread synchronization
in the server should go here
In our chat server, synchronization is enforced in three concrete code sections to prevent 
deadlocks or undue contention. First, in server.cpp within the Server::find_or_create_room() 
method, we wrap the calls to m_rooms.find(room_name) and m_rooms[room_name] = new Room (...) 
inside a Guard(m_lock) critical section protecting the pthread_mutex_t m_lock, ensuring that 
the lookup and insertion into the global room map. Second, in Room.cpp, we protect the members
set in Room::add_member() and Room::remove_member() with Guard(lock), and in Room::broadcast_message(). 
We briefly hold the same Guard(lock) to copy members into a local vector before releasing the lock, 
which allows the actual enqueue() calls on each MessageQueue to occur outside the critical section 
so that join/leave operations are never blocked by a broadcast. Third, in message_queue.cpp, 
MessageQueue::enqueue() locks m_lock to push new messages onto m_messages and then calls sem_post(&m_avail), 
while MessageQueue::dequeue() blocks in sem_wait(&m_avail) and then locks m_lock to pop a message, which 
makes the correct ordering without waiting for others. By scoping each mutex to a single class, never 
having more than one mutex at a time, and detaching each worker thread (pthread_detach) immediately, 
we achieve safe concurrent access, correct message delivery order, and high throughput under multithreaded 
load.