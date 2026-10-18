/**
 * Simple HTTP Web Server in C
 * Uses standard POSIX sockets to listen for HTTP requests and return HTML.
 * Compatible with Linux, macOS, and other Unix-like systems.
 */

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 2048

int main() {
  int server_fd, client_fd;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[BUFFER_SIZE] = {0};

  // HTTP Header and Body Response
  const char *http_response =
      "HTTP/1.1 200 OK\r\n"
      "Content-Type: text/html; charset=utf-8\r\n"
      "Connection: close\r\n"
      "\r\n"
      "<!DOCTYPE html>"
      "<html>"
      "<head>"
      "    <title>My C Web Server</title>"
      "    <style>"
      "        body { font-family: sans-serif; background-color: #0f172a; "
      "color: #f8fafc; display: flex; flex-direction: column; align-items: "
      "center; justify-content: center; height: 100vh; margin: 0; }"
      "        .card { background-color: #1e293b; padding: 2rem; "
      "border-radius: 1rem; box-shadow: 0 4px 6px -1px rgba(0,0,0,0.1); "
      "border: 1px solid #334155; text-align: center; }"
      "        h1 { color: #38bdf8; margin-top: 0; }"
      "        p { color: #94a3b8; }"
      "    </style>"
      "</head>"
      "<body>"
      "    <div class='card'>"
      "        <h1>Hello from C!</h1>"
      "        <p>This page was served entirely by a custom-built C web "
      "server.</p>"
      "        <p style='font-size: 0.8rem; color: #64748b;'>Running on raw "
      "POSIX sockets</p>"
      "    </div>"
      "</body>"
      "</html>";

  // 1. Create socket file descriptor
  // AF_INET: IPv4 protocol
  // SOCK_STREAM: TCP connection-oriented protocol
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // 2. Set socket options to reuse the address and port (avoids "Address
  // already in use" errors)
  int opt = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // 3. Define the server address configurations
  address.sin_family = AF_INET;
  address.sin_addr.s_addr =
      INADDR_ANY;                 // Bind to all available network interfaces
  address.sin_port = htons(PORT); // Convert port number to network byte order

  // 4. Bind the socket to the port and address
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("Bind failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  // 5. Start listening for incoming connections
  // Backlog queue limit set to 10
  if (listen(server_fd, 10) < 0) {
    perror("Listen failed");
    close(server_fd);
    exit(EXIT_FAILURE);
  }

  printf("[Success] C Web Server is running on http://localhost:%d/\n", PORT);
  printf("Press Ctrl+C to stop the server.\n\n");

  // 6. Server Loop: Continuously accept and handle connections
  while (1) {
    // Accept blocks the execution thread until a client connects
    if ((client_fd = accept(server_fd, (struct sockaddr *)&address,
                            (socklen_t *)&addrlen)) < 0) {
      perror("Accept connection failed");
      continue;
    }

    // Read incoming request data from client
    memset(buffer, 0, BUFFER_SIZE);
    ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
      perror("Read failed");
      close(client_fd);
      continue;
    }

    // Log the first line of the received request (e.g. "GET / HTTP/1.1")
    char *first_line = strtok(buffer, "\r\n");
    if (first_line != NULL) {
      printf("[Request] %s\n", first_line);
    }

    // Send the HTTP response back to the client
    write(client_fd, http_response, strlen(http_response));

    // Close the connection with the client
    close(client_fd);
  }

  // Close server file descriptor (unreachable in infinite loop, but good
  // practice)
  close(server_fd);
  return 0;
}
