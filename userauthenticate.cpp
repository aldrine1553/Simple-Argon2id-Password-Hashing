#include <iostream>
#include <unordered_map>
#include <string>
#include <unistd.h>
#include <termios.h>
#include <sodium.h>

using namespace std;

class Accounts {
  private:
  unordered_map<string, string> account;

  public:
  Accounts() {
    if (sodium_init() < 0) {
      throw runtime_error("Something went wrong to initialize");
    }
  }

  bool addUser(const string &name, const string &password) {
    char hashed_password[crypto_pwhash_STRBYTES];
    if (crypto_pwhash_str(hashed_password, password.c_str(), password.size(), crypto_pwhash_OPSLIMIT_INTERACTIVE, crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0) {
      return false; 
    }

    account[name] = hashed_password;
    return true;
  }
 
  static string readPassword(const string &input) {
    cout << input;
    termios old_settings, new_settings;
    tcgetattr(STDIN_FILENO, &old_settings);
    new_settings = old_settings;
    new_settings.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);

    string password;
    getline(cin, password);

    tcsetattr(STDIN_FILENO, TCSANOW, &old_settings);
    cout << "\n";
    return password;
  } 

  bool userExist(const string &name) {
    return account.find(name) != account.end();
  }

  bool loginUser(const string &name, const string &password) {
    auto it = account.find(name);
    if(it == account.end()) return false;
    
    return crypto_pwhash_str_verify(it->second.c_str(), password.c_str(), password.size()) == 0;
  }

};

int main() {
	Accounts users;
  
  users.addUser("Dummy1", "123"); // you can customize the username and password
  users.addUser("Dummy2", "213");

  string name, password;
  cout << "Enter username: ";
  getline(cin, name);

  password = users.readPassword("Enter password: ");

  if (users.loginUser(name, password)) {
    cout << "Welcome " << name;
  }

  else {
    cout << "Wrong name or password.";
  }

	return 0;
}
