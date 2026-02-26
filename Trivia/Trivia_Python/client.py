import socket
import json

SIGNUP_CODE = 21
SIGNUP_SUCCED = 22
LOGIN_CODE = 11
LOGIN_SUCCED = 12
ERROR_CODE = 44

# Colors
class Colors:
    GREEN = '\033[92m'
    RED = '\033[91m'
    END = '\033[0m'


# Function checks if signup is working by sending
# correct message to the server and trying to receive 202 as correct result
# gets: client socket
# returns: if signup succeeded
def check_signup(client_socket, client_name, client_pass, client_email):
    signup_data = {'username': client_name, 'password': client_pass, 'email': client_email}
    signup_json = json.dumps(signup_data)
    su_msg = bytes([SIGNUP_CODE]) + len(signup_json).to_bytes(2, byteorder='big') + signup_json.encode('utf-8')
    print(f"Trying to signup with next message: {Colors.RED}{SIGNUP_CODE}{Colors.END}, {len(signup_json)} {signup_json}")
    print("Expected to get succeeded!")
    client_socket.sendall(su_msg)
    msg = client_socket.recv(1024)
    code = msg[0]
    if SIGNUP_SUCCED == code:
        print(f'{Colors.GREEN}Signup succeeded!{Colors.END}')
        return True
    else:
        print(f"{Colors.RED}Signup failed!{Colors.END}")
        return False


# Function checks if login is working by sending
# correct message to the server and trying to receive 102 as correct result
# gets: client socket
# returns: if login succeeded
def check_login(client_socket, client_name, client_pass):
    login_data = {'username': client_name, 'password': client_pass}
    login_json = json.dumps(login_data)
    login_msg = bytes([LOGIN_CODE]) + len(login_json).to_bytes(2, byteorder='big') + login_json.encode('utf-8')
    print(f"Trying to login with next message: {Colors.RED}{LOGIN_CODE}{Colors.END}, {len(login_json)} {login_json}")
    client_socket.sendall(login_msg)
    msg = client_socket.recv(1024)
    code = msg[0]
    if LOGIN_SUCCED == code:
        print(f'{Colors.GREEN}Login succeeded!{Colors.END}')
        return True
    else:
        print(f"{Colors.RED}Login failed!{Colors.END}")
        return False


# Function checks if error is working by sending
# correct message to the server and trying to receive 404 as correct result
# gets: client socket
# returns: if error succeeded
def check_error(client_socket):
    dump_msg = bytes([255]) + (5).to_bytes(2, byteorder='big') + ('abcde').encode('utf-8')
    print("Trying to send a dump message: 4005abcde")
    client_socket.sendall(dump_msg)
    msg = client_socket.recv(1024)
    code = msg[0]
    if ERROR_CODE == code:
        print(f'{Colors.GREEN}Error test succeeded!{Colors.END}')
        return True
    else:
        print(f"{Colors.RED}Error test failed!{Colors.END}")
        return False


def main():
    host = 'localhost'
    port = 8060

    client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    try:
        client_socket.connect((host, port))  # Connect to the server
        print("Connected to server")
        

        
        print("Expect to get an error message!")
        if not check_error(client_socket):  # checking error
            return
        
   
        
        print("Expect to get succeeded!")
        if not check_signup(client_socket, "Denis", "1234", "a@gmail.com"):  # checking signup
            return
        
        print("Trying to signup for a second time, when already signed up")
        print("Expect to get an Error")
        if check_signup(client_socket, "Denis", "1234", "a@gmail.com"):
            print(f"{Colors.RED}Failed, signed up twice!{Colors.END}")
            return

        if check_login(client_socket, "Denis", "1234"):
            print(f"{Colors.RED}Failed, did a login  in menu handler!{Colors.END}")
            return

        client_socket.close()# Disconnect from the socket
        # Reconnect
        client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        try:
            client_socket.connect((host, port))  
            
            print("Trying to login with user that is not in database!Expected to fail!")
            if check_login(client_socket, "Den#@1321", "1234"):
                print(f"{Colors.RED}Failed, login with unexisting user!{Colors.END}")
                return
            
            print("Trying to signup with existing in database username!")
            if check_signup(client_socket, "Denis", "1234", "a@gmail.com"):
                print(f"{Colors.RED}Failed, signed up with existing in database name!{Colors.END}")
                return
            
            print("Trying to connect with wrong password!")
            if check_login(client_socket, "Denis", "4444"):
                print(f"{Colors.RED}Failed, logged in with wrong password!{Colors.END}")
                return
            print("Trying to connect with created user!Expected to secced.")
            if not(check_login(client_socket, "Denis", "1234")):
                print(f"{Colors.RED}Failed, a login with existing user failed!{Colors.END}")
                return


            print(f'{Colors.GREEN}All tests have been passed successfully!{Colors.END}')
        except Exception as e:
            print("Error:", e)
        
    except Exception as e:
        print("Error:", e)

    finally:
        client_socket.close()

if __name__ == "__main__":
    main()

