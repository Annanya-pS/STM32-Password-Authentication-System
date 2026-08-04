import csv
import os

FILE_NAME = "users.csv"


def initialize_database():
    if not os.path.exists(FILE_NAME):
        with open(FILE_NAME, "w", newline="") as file:
            writer = csv.writer(file)
            writer.writerow(["Username", "Password"])


def verify_login(username, password):

    with open(FILE_NAME, "r", newline="") as file:

        reader = csv.DictReader(file)

        for row in reader:

            if row["Username"] == username:

                if row["Password"] == password:
                    return "AUTH_SUCCESS"

                else:
                    return "AUTH_FAIL"

    return "AUTH_FAIL"


def check_new_user(username):

    with open(FILE_NAME, "r", newline="") as file:

        reader = csv.DictReader(file)

        for row in reader:

            if row["Username"] == username:
                return "USER_EXISTS"

    return "USER_NOT_FOUND"


def save_user(username, password):

    if check_new_user(username) == "USER_EXISTS":
        return "USER_EXISTS"

    with open(FILE_NAME, "a", newline="") as file:

        writer = csv.writer(file)

        writer.writerow([username, password])

    return "REGISTER_SUCCESS"