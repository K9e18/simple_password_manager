#include <iostream>
#include <string>
#include <ctime>
#include <fstream>
#include <random>
#include <algorithm>

/* Encrypt/Decrypt (Caesar-like) */
std::string encrypt(std::string data, int key) {
    for (size_t i = 0; i < data.length(); ++i) {
        data[i] = static_cast<char>(static_cast<unsigned char>(data[i]) + key);
    }
    return data;
}
std::string decipher(std::string data, int key) {
    for (size_t i = 0; i < data.length(); ++i) {
        data[i] = static_cast<char>(static_cast<unsigned char>(data[i]) - key);
    }
    return data;
}

/* Key from master password */
int generateKey(const std::string &masterPassword) {
    int key = 0;
    for (unsigned char c : masterPassword) key += c;
    return (key % 26) + 1;
}

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());

    const std::string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*";
    const std::string checkWord = "AUTH_OK";
    const char *vaultName = ".vault.txt";

    std::string master;
    std::cout << "--- SECURE VAULT LOGIN ---\nEnter Master Password: ";
    std::getline(std::cin, master);
    int myKey = generateKey(master);

    std::ifstream testFile(vaultName);
    if (!testFile.is_open()) {
        std::ofstream createFile(vaultName);
        if (!createFile.is_open()) {
            std::cout << "[Error]: Cannot create vault file.\n";
            return 1;
        }
        createFile << encrypt(checkWord, myKey) << std::endl;
        createFile.close();
        std::cout << "[System]: New vault created successfully.\n";
    } else {
        std::string firstLine;
        std::getline(testFile, firstLine);
        testFile.close();
        if (decipher(firstLine, myKey) != checkWord) {
            std::cout << "[Error]: Invalid Master Password! Access Denied.\n";
            return 0;
        }
        std::cout << "[System]: Access Granted.\n";
    }

    int choice;
    while (true) {
        std::cout << "\n<-- Password Manager 2026 -->\n";
        std::cout << "1. Generate & Save New Password\n";
        std::cout << "2. View All Saved Passwords\n";
        std::cout << "3. Exit\n";
        std::cout << "Selection: ";

        if (!(std::cin >> choice)) break;
        std::cin.ignore(1000, '\n');
        if (choice == 3) break;

        switch (choice) {
            case 1: {
                std::string serviceName, password;
                std::cout << "Enter Service Name: ";
                std::getline(std::cin, serviceName);

                int length;
                std::cout << "Enter Password Length: ";
                if (!(std::cin >> length) || length <= 0) {
                    std::cin.clear();
                    std::cin.ignore(1000, '\n');
                    std::cout << "[Error]: Invalid length.\n";
                    break;
                }
                std::uniform_int_distribution<size_t> dist(0, chars.size() - 1);
                for (int i = 0; i < length; ++i) password += chars[dist(gen)];

                std::string encryptedPass = encrypt(password, myKey);

                std::ofstream outFile(vaultName, std::ios::app);
                if (!outFile.is_open()) {
                    std::cout << "[Error]: Cannot open vault for writing.\n";
                } else {
                    outFile << serviceName << ":" << encryptedPass << std::endl;
                    outFile.close();
                    std::cout << "[Success]: Saved for " << serviceName << ": " << password << std::endl;
                }

                std::fill(password.begin(), password.end(), '\0');
                break;
            }

            case 2: {
                std::ifstream inFile(vaultName);
                if (!inFile.is_open()) {
                    std::cout << "[Error]: Cannot open vault for reading.\n";
                    break;
                }
                std::string line;
                std::getline(inFile, line); // skip auth token
                std::cout << "\n--- Your Credentials ---\n";
                bool found = false;
                while (std::getline(inFile, line)) {
                    size_t pos = line.find(':');
                    if (pos != std::string::npos) {
                        std::string service = line.substr(0, pos);
                        std::string encryptedPass = line.substr(pos + 1);
                        std::cout << service << " -> " << decipher(encryptedPass, myKey) << std::endl;
                        found = true;
                    }
                }
                if (!found) std::cout << "No passwords found in the vault.\n";
                inFile.close();
                break;
            }

            default:
                std::cout << "[Error]: Invalid choice. Please try again.\n";
        }
    }

    return 0;
}

