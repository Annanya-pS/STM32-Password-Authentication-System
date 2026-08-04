import serial
import time

from database import verify_login
from database import check_new_user
from database import save_user
from database import initialize_database


# ------------------------------------
# CHANGE COM PORT LATER
# ------------------------------------

PORT = "COM3"
BAUD = 115200


initialize_database()

ser = serial.Serial(PORT, BAUD, timeout=1)

time.sleep(2)

ser.reset_input_buffer()
ser.reset_output_buffer()

print("--------------------------------")
print("STM32 Authentication System")
print("--------------------------------")

while True:

    print("\n1. Login")
    print("2. Register")

    choice = input("Enter Choice : ")

    if choice == "1":

        ser.write(b"LOGIN\r\n")

    elif choice == "2":

        ser.write(b"REGISTER\r\n")

    else:

        print("Invalid Choice")

        continue

    username = ""
    password = ""

    start_time = time.time()

    while True:
        if time.time() - start_time > 10:

            print("\nSTM32 Not Responding\n")
            break

        if ser.in_waiting:

            start_time = time.time()

            packet = ser.readline().decode(errors="ignore").strip()

            print("STM32 :", packet)

            packetParts = packet.split(",")

            command = packetParts[0]

            # ----------------------------------

            if command == "ENTER_USERNAME":

                while True:

                    username = input("Username : ")

                    if len(username) <= 20:
                        break

                    print("Maximum 20 characters.")

                message = f"USERNAME,{username}\r\n"

                ser.write(message.encode())

            # ----------------------------------

            elif command == "ENTER_PASSWORD":

                while True:
                    password = input("Password : ")

                    if len(password) ==8:
                        break

                    print("Password bust be exactly 8 characters.")

                message = f"PASSWORD,{password}\r\n"

                ser.write(message.encode())

            # ----------------------------------

            elif command == "VERIFY_LOGIN":

                user = packetParts[1]
                pwd = packetParts[2]

                response = verify_login(user, pwd)

                ser.write((response + "\r\n").encode())

            # ----------------------------------

            elif command == "CHECK_NEW_USER":

                user = packetParts[1]

                response = check_new_user(user)

                ser.write((response + "\r\n").encode())

            # ----------------------------------

            elif command == "SAVE_USER":

                user = packetParts[1]
                pwd = packetParts[2]

                response = save_user(user, pwd)

                ser.write((response + "\r\n").encode())

            # ----------------------------------

            elif command == "ACCESS_GRANTED":

                print("\nLOGIN SUCCESSFUL\n")

                break

            # ----------------------------------

            elif command == "ACCESS_DENIED":

                print("\nLOGIN FAILED\n")

                break

            # ----------------------------------

            elif command == "USER_ALREADY_EXISTS":

                print("\nUSER ALREADY EXISTS\n")

                break

            # ----------------------------------

            elif command == "REGISTRATION_SUCCESSFUL":

                print("\nREGISTRATION SUCCESSFUL\n")

                break