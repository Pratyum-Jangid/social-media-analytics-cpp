#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <limits>
#include <regex>

#ifdef _WIN32
    #include <direct.h>
    #define mkdir(path, mode) _mkdir(path)
#else
    #include <sys/stat.h>
#endif

using namespace std;

// Utility Functions
string generateId(const string& prefix) {
    srand(time(0) + rand());
    stringstream ss;
    ss << prefix << "_";
    for(int i = 0; i < 8; i++) {
        ss << char('A' + rand() % 26);
    }
    return ss.str();
}

string getCurrentTimestamp() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << (1900 + ltm->tm_year) << "-"
       << setfill('0') << setw(2) << (1 + ltm->tm_mon) << "-"
       << setfill('0') << setw(2) << ltm->tm_mday << " "
       << setfill('0') << setw(2) << ltm->tm_hour << ":"
       << setfill('0') << setw(2) << ltm->tm_min << ":"
       << setfill('0') << setw(2) << ltm->tm_sec;
    return ss.str();
}

string getDateForReport() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    stringstream ss;
    ss << (1900 + ltm->tm_year)
       << setfill('0') << setw(2) << (1 + ltm->tm_mon)
       << setfill('0') << setw(2) << ltm->tm_mday << "_"
       << setfill('0') << setw(2) << ltm->tm_hour
       << setfill('0') << setw(2) << ltm->tm_min
       << setfill('0') << setw(2) << ltm->tm_sec;
    return ss.str();
}

bool isValidEmail(const string& email) {
    regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return regex_match(email, pattern);
}

void createDirectory(const string& path) {
    mkdir(path.c_str(), 0777);
}

vector<string> split(const string& str, char delimiter) {
    vector<string> tokens;
    stringstream ss(str);
    string token;
    while(getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

long long getLongInput(const string& prompt) {
    long long value;
    while(true) {
        cout << prompt;
        if(cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a non-negative number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int getIntInput(const string& prompt) {
    int value;
    while(true) {
        cout << prompt;
        if(cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a non-negative number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getStringInput(const string& prompt) {
    string value;
    while(true) {
        cout << prompt;
        getline(cin, value);
        if(!value.empty()) {
            return value;
        }
        cout << "Input cannot be empty!\n";
    }
}

int getChoice(const string& prompt, int min, int max) {
    int choice;
    while(true) {
        cout << prompt;
        if(cin >> choice && choice >= min && choice <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        cout << "Invalid choice! Please select between " << min << " and " << max << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Classes
class User {
public:
    string userId;
    string username;
    string email;
    string createdDate;
    
    User() {}
    User(string id, string uname, string mail, string date) 
        : userId(id), username(uname), email(mail), createdDate(date) {}
    
    string toString() const {
        return userId + "|" + username + "|" + email + "|" + createdDate;
    }
    
    static User fromString(const string& line) {
        vector<string> parts = split(line, '|');
        if(parts.size() >= 4) {
            return User(parts[0], parts[1], parts[2], parts[3]);
        }
        return User();
    }
};

class Account {
public:
    string accountId;
    string userId;
    string platform;
    string username;
    long long followers;
    long long following;
    long long totalPosts;
    string createdDate;
    long long extra1, extra2, extra3;
    
    Account() : followers(0), following(0), totalPosts(0), extra1(0), extra2(0), extra3(0) {}
    
    string toString() const {
        stringstream ss;
        ss << accountId << "|" << userId << "|" << platform << "|" << username << "|"
           << followers << "|" << following << "|" << totalPosts << "|" << createdDate << "|"
           << extra1 << "|" << extra2 << "|" << extra3;
        return ss.str();
    }
    
    static Account fromString(const string& line) {
        Account acc;
        vector<string> parts = split(line, '|');
        if(parts.size() >= 11) {
            acc.accountId = parts[0];
            acc.userId = parts[1];
            acc.platform = parts[2];
            acc.username = parts[3];
            acc.followers = stoll(parts[4]);
            acc.following = stoll(parts[5]);
            acc.totalPosts = stoll(parts[6]);
            acc.createdDate = parts[7];
            acc.extra1 = stoll(parts[8]);
            acc.extra2 = stoll(parts[9]);
            acc.extra3 = stoll(parts[10]);
        }
        return acc;
    }
    
    double getEngagementRate() const {
        if(platform == "YouTube") {
            if(followers == 0 || totalPosts == 0) return 0.0;
            return (double)extra1 / followers / totalPosts * 100;
        } else if(platform == "Instagram") {
            if(followers == 0 || totalPosts == 0) return 0.0;
            return (double)extra2 / followers / totalPosts * 100;
        } else if(platform == "Twitter") {
            if(followers == 0 || totalPosts == 0) return 0.0;
            return (double)extra2 / followers / totalPosts * 100;
        } else if(platform == "Facebook") {
            if(followers == 0 || totalPosts == 0) return 0.0;
            return (double)(extra2 + extra3) / followers / totalPosts * 100;
        }
        return 0.0;
    }
};

class Content {
public:
    string contentId;
    string accountId;
    string contentType;
    string title;
    long long views;
    long long likes;
    long long comments;
    long long shares;
    string uploadDate;
    long long extra1, extra2, extra3;
    
    Content() : views(0), likes(0), comments(0), shares(0), extra1(0), extra2(0), extra3(0) {}
    
    string toString() const {
        stringstream ss;
        ss << contentId << "|" << accountId << "|" << contentType << "|" << title << "|"
           << views << "|" << likes << "|" << comments << "|" << shares << "|" << uploadDate << "|"
           << extra1 << "|" << extra2 << "|" << extra3;
        return ss.str();
    }
    
    static Content fromString(const string& line) {
        Content content;
        vector<string> parts = split(line, '|');
        if(parts.size() >= 12) {
            content.contentId = parts[0];
            content.accountId = parts[1];
            content.contentType = parts[2];
            content.title = parts[3];
            content.views = stoll(parts[4]);
            content.likes = stoll(parts[5]);
            content.comments = stoll(parts[6]);
            content.shares = stoll(parts[7]);
            content.uploadDate = parts[8];
            content.extra1 = stoll(parts[9]);
            content.extra2 = stoll(parts[10]);
            content.extra3 = stoll(parts[11]);
        }
        return content;
    }
    
    double getEngagementRate() const {
        if(contentType == "Video") {
            if(views == 0) return 0.0;
            return (double)(likes + comments + shares) / views * 100;
        } else if(contentType == "Reel") {
            if(extra1 == 0) return 0.0;
            return (double)(likes + comments + shares + extra2) / extra1 * 100;
        } else if(contentType == "Post") {
            if(extra1 == 0) return 0.0;
            return (double)(likes + comments + shares) / extra1 * 100;
        } else if(contentType == "Tweet") {
            if(views == 0) return 0.0;
            return (double)(likes + extra2 + comments) / views * 100;
        }
        return 0.0;
    }
};

// Data Manager
class DataManager {
private:
    string dataDir = "data/";
    string reportDir = "reports/";
    
public:
    DataManager() {
        createDirectory(dataDir);
        createDirectory(reportDir);
    }
    
    vector<User> loadUsers() {
        vector<User> users;
        ifstream file(dataDir + "users.txt");
        string line;
        while(getline(file, line)) {
            if(!line.empty()) {
                users.push_back(User::fromString(line));
            }
        }
        file.close();
        return users;
    }
    
    void saveUser(const User& user) {
        ofstream file(dataDir + "users.txt", ios::app);
        file << user.toString() << endl;
        file.close();
    }
    
    vector<Account> loadAccounts() {
        vector<Account> accounts;
        ifstream file(dataDir + "accounts.txt");
        string line;
        while(getline(file, line)) {
            if(!line.empty()) {
                accounts.push_back(Account::fromString(line));
            }
        }
        file.close();
        return accounts;
    }
    
    void saveAccount(const Account& account) {
        ofstream file(dataDir + "accounts.txt", ios::app);
        file << account.toString() << endl;
        file.close();
    }
    
    void updateAccount(const Account& account) {
        vector<Account> accounts = loadAccounts();
        ofstream file(dataDir + "accounts.txt");
        for(const auto& acc : accounts) {
            if(acc.accountId == account.accountId) {
                file << account.toString() << endl;
            } else {
                file << acc.toString() << endl;
            }
        }
        file.close();
    }
    
    void deleteAccount(const string& accountId) {
        vector<Account> accounts = loadAccounts();
        ofstream file(dataDir + "accounts.txt");
        for(const auto& acc : accounts) {
            if(acc.accountId != accountId) {
                file << acc.toString() << endl;
            }
        }
        file.close();
    }
    
    vector<Content> loadContent() {
        vector<Content> contents;
        ifstream file(dataDir + "content.txt");
        string line;
        while(getline(file, line)) {
            if(!line.empty()) {
                contents.push_back(Content::fromString(line));
            }
        }
        file.close();
        return contents;
    }
    
    void saveContent(const Content& content) {
        ofstream file(dataDir + "content.txt", ios::app);
        file << content.toString() << endl;
        file.close();
    }
    
    void updateContent(const Content& content) {
        vector<Content> contents = loadContent();
        ofstream file(dataDir + "content.txt");
        for(const auto& cont : contents) {
            if(cont.contentId == content.contentId) {
                file << content.toString() << endl;
            } else {
                file << cont.toString() << endl;
            }
        }
        file.close();
    }
    
    void deleteContent(const string& contentId) {
        vector<Content> contents = loadContent();
        ofstream file(dataDir + "content.txt");
        for(const auto& cont : contents) {
            if(cont.contentId != contentId) {
                file << cont.toString() << endl;
            }
        }
        file.close();
    }
    
    string getReportPath(const string& filename) {
        return reportDir + filename;
    }
};

// Application
class SocialMediaAnalytics {
private:
    DataManager dataManager;
    User* currentUser;
    
public:
    SocialMediaAnalytics() : currentUser(nullptr) {}
    
    ~SocialMediaAnalytics() {
        if(currentUser) delete currentUser;
    }
    
    void run() {
        cout << "\n========================================\n";
        cout << "  SOCIAL MEDIA ANALYTICS PLATFORM\n";
        cout << "========================================\n";
        
        while(true) {
            if(!currentUser) {
                cout << "\n1. Register\n2. Login\n3. Exit\n";
                int choice = getChoice("Enter choice: ", 1, 3);
                
                if(choice == 1) registerUser();
                else if(choice == 2) login();
                else break;
            } else {
                mainMenu();
            }
        }
        
        cout << "\nThank you for using Social Media Analytics Platform!\n";
    }
    
private:
    void registerUser() {
        cout << "\n--- USER REGISTRATION ---\n";
        string username = getStringInput("Enter username: ");
        
        vector<User> users = dataManager.loadUsers();
        for(const auto& user : users) {
            if(user.username == username) {
                cout << "Username already exists!\n";
                return;
            }
        }
        
        string email = getStringInput("Enter email: ");
        if(!isValidEmail(email)) {
            cout << "Invalid email format!\n";
            return;
        }
        
        for(const auto& user : users) {
            if(user.email == email) {
                cout << "Email already registered!\n";
                return;
            }
        }
        
        User newUser(generateId("USER"), username, email, getCurrentTimestamp());
        dataManager.saveUser(newUser);
        cout << "Registration successful! User ID: " << newUser.userId << endl;
    }
    
    void login() {
        cout << "\n--- USER LOGIN ---\n";
        string username = getStringInput("Enter username: ");
        
        vector<User> users = dataManager.loadUsers();
        for(const auto& user : users) {
            if(user.username == username) {
                currentUser = new User(user);
                cout << "Welcome back, " << username << "!\n";
                return;
            }
        }
        
        cout << "User not found!\n";
    }
    
    void mainMenu() {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Manage Accounts\n";
        cout << "2. Manage Content\n";
        cout << "3. View Analytics\n";
        cout << "4. Generate Reports\n";
        cout << "5. Logout\n";
        
        int choice = getChoice("Enter choice: ", 1, 5);
        
        switch(choice) {
            case 1: manageAccountsMenu(); break;
            case 2: manageContentMenu(); break;
            case 3: viewAnalyticsMenu(); break;
            case 4: generateReportsMenu(); break;
            case 5: logout(); break;
        }
    }
    
    void logout() {
        delete currentUser;
        currentUser = nullptr;
        cout << "Logged out successfully!\n";
    }
    
    void manageAccountsMenu() {
        cout << "\n--- MANAGE ACCOUNTS ---\n";
        cout << "1. Add Account\n";
        cout << "2. View All Accounts\n";
        cout << "3. Update Account Stats\n";
        cout << "4. Delete Account\n";
        cout << "5. Back\n";
        
        int choice = getChoice("Enter choice: ", 1, 5);
        
        switch(choice) {
            case 1: addAccount(); break;
            case 2: viewAllAccounts(); break;
            case 3: updateAccountStats(); break;
            case 4: deleteAccount(); break;
            case 5: return;
        }
    }
    
    void addAccount() {
        cout << "\nSelect Platform:\n";
        cout << "1. YouTube\n2. Instagram\n3. Twitter\n4. Facebook\n";
        int platform = getChoice("Enter choice: ", 1, 4);
        
        Account account;
        account.accountId = generateId("ACC");
        account.userId = currentUser->userId;
        account.createdDate = getCurrentTimestamp();
        
        switch(platform) {
            case 1:
                account.platform = "YouTube";
                account.username = getStringInput("Enter channel username: ");
                break;
            case 2:
                account.platform = "Instagram";
                account.username = getStringInput("Enter profile username: ");
                break;
            case 3:
                account.platform = "Twitter";
                account.username = getStringInput("Enter Twitter handle: ");
                break;
            case 4:
                account.platform = "Facebook";
                account.username = getStringInput("Enter page name: ");
                break;
        }
        
        dataManager.saveAccount(account);
        cout << "Account added successfully! ID: " << account.accountId << endl;
    }
    
    void viewAllAccounts() {
        vector<Account> accounts = dataManager.loadAccounts();
        bool found = false;
        
        cout << "\n========== YOUR ACCOUNTS ==========\n";
        for(const auto& acc : accounts) {
            if(acc.userId == currentUser->userId) {
                found = true;
                cout << "\nPlatform: " << acc.platform << endl;
                cout << "Username: " << acc.username << endl;
                cout << "Account ID: " << acc.accountId << endl;
                cout << "Followers: " << acc.followers << endl;
                cout << "Following: " << acc.following << endl;
                cout << "Total Posts: " << acc.totalPosts << endl;
                
                if(acc.platform == "YouTube") {
                    cout << "Total Views: " << acc.extra1 << endl;
                    cout << "Subscribers: " << acc.followers << endl;
                    cout << "Total Videos: " << acc.totalPosts << endl;
                } else if(acc.platform == "Instagram") {
                    cout << "Total Reels: " << acc.extra1 << endl;
                    cout << "Reel Views: " << acc.extra2 << endl;
                    cout << "Total Likes: " << acc.extra3 << endl;
                } else if(acc.platform == "Twitter") {
                    cout << "Total Tweets: " << acc.totalPosts << endl;
                    cout << "Impressions: " << acc.extra1 << endl;
                    cout << "Retweets: " << acc.extra2 << endl;
                } else if(acc.platform == "Facebook") {
                    cout << "Total Reach: " << acc.extra1 << endl;
                    cout << "Total Shares: " << acc.extra2 << endl;
                    cout << "Total Comments: " << acc.extra3 << endl;
                }
                
                cout << "Engagement Rate: " << fixed << setprecision(2) << acc.getEngagementRate() << "%" << endl;
                cout << "-----------------------------------\n";
            }
        }
        
        if(!found) {
            cout << "No accounts found. Add an account first!\n";
        }
    }
    
    void updateAccountStats() {
        string accountId = getStringInput("Enter Account ID: ");
        
        vector<Account> accounts = dataManager.loadAccounts();
        Account* account = nullptr;
        
        for(auto& acc : accounts) {
            if(acc.accountId == accountId && acc.userId == currentUser->userId) {
                account = &acc;
                break;
            }
        }
        
        if(!account) {
            cout << "Account not found or access denied!\n";
            return;
        }
        
        cout << "\nUpdating stats for " << account->platform << " - " << account->username << endl;
        
        if(account->platform == "YouTube") {
            account->followers = getLongInput("Subscribers: ");
            account->extra1 = getLongInput("Total Views: ");
            account->totalPosts = getIntInput("Total Videos: ");
        } else if(account->platform == "Instagram") {
            account->followers = getLongInput("Followers: ");
            account->following = getLongInput("Following: ");
            account->totalPosts = getIntInput("Total Posts: ");
            account->extra1 = getLongInput("Total Reels: ");
            account->extra2 = getLongInput("Total Reel Views: ");
            account->extra3 = getLongInput("Total Likes: ");
        } else if(account->platform == "Twitter") {
            account->followers = getLongInput("Followers: ");
            account->following = getLongInput("Following: ");
            account->totalPosts = getIntInput("Total Tweets: ");
            account->extra1 = getLongInput("Total Impressions: ");
            account->extra2 = getLongInput("Total Retweets: ");
        } else if(account->platform == "Facebook") {
            account->followers = getLongInput("Followers: ");
            account->following = getLongInput("Following: ");
            account->totalPosts = getIntInput("Total Posts: ");
            account->extra1 = getLongInput("Total Reach: ");
            account->extra2 = getLongInput("Total Shares: ");
            account->extra3 = getLongInput("Total Comments: ");
        }
        
        dataManager.updateAccount(*account);
        cout << "Account stats updated successfully!\n";
        cout << "New Engagement Rate: " << fixed << setprecision(2) << account->getEngagementRate() << "%" << endl;
    }
    
    void deleteAccount() {
        string accountId = getStringInput("Enter Account ID to delete: ");
        
        vector<Account> accounts = dataManager.loadAccounts();
        bool found = false;
        
        for(const auto& acc : accounts) {
            if(acc.accountId == accountId && acc.userId == currentUser->userId) {
                found = true;
                break;
            }
        }
        
        if(!found) {
            cout << "Account not found or access denied!\n";
            return;
        }
        
        cout << "Are you sure you want to delete this account? (yes/no): ";
        string confirm;
        getline(cin, confirm);
        
        if(confirm == "yes" || confirm == "Yes" || confirm == "YES") {
            dataManager.deleteAccount(accountId);
            cout << "Account deleted successfully!\n";
        } else {
            cout << "Deletion cancelled.\n";
        }
    }
    
    void manageContentMenu() {
        cout << "\n--- MANAGE CONTENT ---\n";
        cout << "1. Add Content\n";
        cout << "2. View Content\n";
        cout << "3. Update Content Stats\n";
        cout << "4. Delete Content\n";
        cout << "5. Back\n";
        
        int choice = getChoice("Enter choice: ", 1, 5);
        
        switch(choice) {
            case 1: addContent(); break;
            case 2: viewContent(); break;
            case 3: updateContentStats(); break;
            case 4: deleteContent(); break;
            case 5: return;
        }
    }
    
    void addContent() {
        vector<Account> accounts = dataManager.loadAccounts();
        vector<Account> userAccounts;
        
        for(const auto& acc : accounts) {
            if(acc.userId == currentUser->userId) {
                userAccounts.push_back(acc);
            }
        }
        
        if(userAccounts.empty()) {
            cout << "No accounts found! Add an account first.\n";
            return;
        }
        
        cout << "\nYour Accounts:\n";
        for(size_t i = 0; i < userAccounts.size(); i++) {
            cout << i+1 << ". " << userAccounts[i].platform << " - " << userAccounts[i].username 
                 << " (ID: " << userAccounts[i].accountId << ")\n";
        }
        
        int accChoice = getChoice("Select account: ", 1, userAccounts.size());
        Account& selectedAccount = userAccounts[accChoice - 1];
        
        Content content;
        content.contentId = generateId("CONT");
        content.accountId = selectedAccount.accountId;
        content.uploadDate = getCurrentTimestamp();
        
        if(selectedAccount.platform == "YouTube") {
            content.contentType = "Video";
            content.title = getStringInput("Enter video title: ");
            content.extra1 = getIntInput("Duration (seconds): ");
        } else if(selectedAccount.platform == "Instagram") {
            cout << "Content Type:\n1. Reel\n2. Post\n";
            int type = getChoice("Select: ", 1, 2);
            content.contentType = (type == 1) ? "Reel" : "Post";
            content.title = getStringInput("Enter " + content.contentType + " caption: ");
        } else if(selectedAccount.platform == "Twitter") {
            content.contentType = "Tweet";
            content.title = getStringInput("Enter tweet text: ");
            content.extra3 = content.title.length();
        } else if(selectedAccount.platform == "Facebook") {
            content.contentType = "Post";
            content.title = getStringInput("Enter post caption: ");
        }
        
        dataManager.saveContent(content);
        cout << "Content added successfully! ID: " << content.contentId << endl;
    }
    
    void viewContent() {
        string accountId = getStringInput("Enter Account ID: ");
        
        vector<Content> contents = dataManager.loadContent();
        bool found = false;
        
        cout << "\n========== CONTENT FOR ACCOUNT " << accountId << " ==========\n";
        for(const auto& cont : contents) {
            if(cont.accountId == accountId) {
                found = true;
                cout << "\nContent ID: " << cont.contentId << endl;
                cout << "Type: " << cont.contentType << endl;
                cout << "Title: " << cont.title << endl;
                cout << "Views/Impressions: " << cont.views << endl;
                cout << "Likes: " << cont.likes << endl;
                cout << "Comments: " << cont.comments << endl;
                cout << "Shares: " << cont.shares << endl;
                cout << "Upload Date: " << cont.uploadDate << endl;
                cout << "Engagement Rate: " << fixed << setprecision(2) << cont.getEngagementRate() << "%" << endl;
                cout << "-----------------------------------\n";
            }
        }
        
        if(!found) {
            cout << "No content found for this account.\n";
        }
    }
    
    void updateContentStats() {
        string contentId = getStringInput("Enter Content ID: ");
        
        vector<Content> contents = dataManager.loadContent();
        Content* content = nullptr;
        
        for(auto& cont : contents) {
            if(cont.contentId == contentId) {
                content = &cont;
                break;
            }
        }
        
        if(!content) {
            cout << "Content not found!\n";
            return;
        }
        
        cout << "\nUpdating stats for " << content->contentType << ": " << content->title << endl;
        
        if(content->contentType == "Video") {
            content->views = getLongInput("Views: ");
            content->likes = getLongInput("Likes: ");
            content->comments = getLongInput("Comments: ");
            content->shares = getLongInput("Shares: ");
        } else if(content->contentType == "Reel") {
            content->views = getLongInput("Views: ");
            content->likes = getLongInput("Likes: ");
            content->comments = getLongInput("Comments: ");
            content->shares = getLongInput("Shares: ");
            content->extra1 = getLongInput("Reach: ");
            content->extra2 = getLongInput("Saves: ");
        } else if(content->contentType == "Post") {
            content->likes = getLongInput("Likes: ");
            content->comments = getLongInput("Comments: ");
            content->shares = getLongInput("Shares: ");
            content->extra1 = getLongInput("Reach: ");
        } else if(content->contentType == "Tweet") {
            content->views = getLongInput("Impressions: ");
            content->likes = getLongInput("Likes: ");
            content->extra2 = getLongInput("Retweets: ");
            content->comments = getLongInput("Comments: ");
        }
        
        dataManager.updateContent(*content);
        cout << "Content stats updated successfully!\n";
        cout << "New Engagement Rate: " << fixed << setprecision(2) << content->getEngagementRate() << "%" << endl;
    }
    
    void deleteContent() {
        string contentId = getStringInput("Enter Content ID to delete: ");
        
        cout << "Are you sure you want to delete this content? (yes/no): ";
        string confirm;
        getline(cin, confirm);
        
        if(confirm == "yes" || confirm == "Yes" || confirm == "YES") {
            dataManager.deleteContent(contentId);
            cout << "Content deleted successfully!\n";
        } else {
            cout << "Deletion cancelled.\n";
        }
    }
    
    void viewAnalyticsMenu() {
        cout << "\n--- VIEW ANALYTICS ---\n";
        cout << "1. Dashboard\n";
        cout << "2. Platform Comparison\n";
        cout << "3. Content Performance Analysis\n";
        cout << "4. Account Details\n";
        cout << "5. Back\n";
        
        int choice = getChoice("Enter choice: ", 1, 5);
        
        switch(choice) {
            case 1: showDashboard(); break;
            case 2: platformComparison(); break;
            case 3: contentPerformanceAnalysis(); break;
            case 4: accountDetails(); break;
            case 5: return;
        }
    }
    
    void showDashboard() {
        vector<Account> accounts = dataManager.loadAccounts();
        vector<Content> contents = dataManager.loadContent();
        
        vector<Account> userAccounts;
        for(const auto& acc : accounts) {
            if(acc.userId == currentUser->userId) {
                userAccounts.push_back(acc);
            }
        }
        
        if(userAccounts.empty()) {
            cout << "\nNo accounts found! Add an account first.\n";
            return;
        }
        
        long long totalFollowers = 0;
        double totalEngagement = 0.0;
        map<string, long long> platformFollowers;
        map<string, double> platformEngagement;
        map<string, int> platformCount;
        
        for(const auto& acc : userAccounts) {
            totalFollowers += acc.followers;
            totalEngagement += acc.getEngagementRate();
            platformFollowers[acc.platform] += acc.followers;
            platformEngagement[acc.platform] += acc.getEngagementRate();
            platformCount[acc.platform]++;
        }
        
        int totalContent = 0;
        for(const auto& cont : contents) {
            for(const auto& acc : userAccounts) {
                if(cont.accountId == acc.accountId) {
                    totalContent++;
                    break;
                }
            }
        }
        
        string bestPlatform;
        double bestEngagement = 0.0;
        for(const auto& pair : platformEngagement) {
            double avgEngagement = pair.second / platformCount[pair.first];
            if(avgEngagement > bestEngagement) {
                bestEngagement = avgEngagement;
                bestPlatform = pair.first;
            }
        }
        
        cout << "\n========== ANALYTICS DASHBOARD ==========\n";
        cout << "Total Accounts: " << userAccounts.size() << endl;
        cout << "Total Followers: " << totalFollowers << endl;
        cout << "Total Content Pieces: " << totalContent << endl;
        cout << "Average Engagement Rate: " << fixed << setprecision(2) 
             << (totalEngagement / userAccounts.size()) << "%" << endl;
        cout << "Best Performing Platform: " << bestPlatform << " 🏆" << endl;
        
        cout << "\n--- Platform Breakdown ---\n";
        for(const auto& pair : platformFollowers) {
            double avgEng = platformEngagement[pair.first] / platformCount[pair.first];
            cout << pair.first << ": " << pair.second << " followers, "
                 << fixed << setprecision(2) << avgEng << "% engagement\n";
        }
        cout << "=========================================\n";
    }
    
    void platformComparison() {
        vector<Account> accounts = dataManager.loadAccounts();
        vector<Account> userAccounts;
        
        for(const auto& acc : accounts) {
            if(acc.userId == currentUser->userId) {
                userAccounts.push_back(acc);
            }
        }
        
        if(userAccounts.size() < 2) {
            cout << "\nNeed at least 2 accounts for comparison!\n";
            return;
        }
        
        cout << "\n========== PLATFORM COMPARISON ==========\n";
        
        double bestEngagement = 0.0;
        string bestPlatform;
        
        for(const auto& acc : userAccounts) {
            cout << "\nPlatform: " << acc.platform << endl;
            cout << "Username: " << acc.username << endl;
            cout << "Followers: " << acc.followers << endl;
            cout << "Total Posts/Content: " << acc.totalPosts << endl;
            cout << "Engagement Rate: " << fixed << setprecision(2) << acc.getEngagementRate() << "%";
            
            if(acc.getEngagementRate() > bestEngagement) {
                bestEngagement = acc.getEngagementRate();
                bestPlatform = acc.platform + " - " + acc.username;
            }
            
            cout << "\n-----------------------------------";
        }
        
        cout << "\n\nBest Performing: " << bestPlatform << " 🏆" << endl;
        cout << "=========================================\n";
    }
    
    void contentPerformanceAnalysis() {
        string accountId = getStringInput("Enter Account ID: ");
        
        vector<Account> accounts = dataManager.loadAccounts();
        bool accountFound = false;
        
        for(const auto& acc : accounts) {
            if(acc.accountId == accountId && acc.userId == currentUser->userId) {
                accountFound = true;
                break;
            }
        }
        
        if(!accountFound) {
            cout << "Account not found or access denied!\n";
            return;
        }
        
        vector<Content> contents = dataManager.loadContent();
        vector<Content> accountContent;
        
        for(const auto& cont : contents) {
            if(cont.accountId == accountId) {
                accountContent.push_back(cont);
            }
        }
        
        if(accountContent.empty()) {
            cout << "No content found for this account!\n";
            return;
        }
        
        sort(accountContent.begin(), accountContent.end(), 
             [](const Content& a, const Content& b) {
                 return a.getEngagementRate() > b.getEngagementRate();
             });
        
        cout << "\n========== TOP 5 PERFORMING CONTENT ==========\n";
        
        int limit = min(5, (int)accountContent.size());
        for(int i = 0; i < limit; i++) {
            const Content& cont = accountContent[i];
            cout << "\n#" << (i+1) << " - " << cont.contentType << endl;
            cout << "Title: " << cont.title << endl;
            cout << "Engagement Rate: " << fixed << setprecision(2) << cont.getEngagementRate() << "%" << endl;
            cout << "Views/Impressions: " << cont.views << endl;
            cout << "Likes: " << cont.likes << endl;
            cout << "-----------------------------------";
        }
        
        long long totalViews = 0;
        long long totalLikes = 0;
        double totalEngagement = 0.0;
        
        for(const auto& cont : accountContent) {
            totalViews += cont.views;
            totalLikes += cont.likes;
            totalEngagement += cont.getEngagementRate();
        }
        
        cout << "\n\n--- Overall Statistics ---\n";
        cout << "Total Views: " << totalViews << endl;
        cout << "Total Likes: " << totalLikes << endl;
        cout << "Average Engagement: " << fixed << setprecision(2) 
             << (totalEngagement / accountContent.size()) << "%" << endl;
        cout << "==============================================\n";
    }
    
    void accountDetails() {
        string accountId = getStringInput("Enter Account ID: ");
        
        vector<Account> accounts = dataManager.loadAccounts();
        Account* account = nullptr;
        
        for(auto& acc : accounts) {
            if(acc.accountId == accountId && acc.userId == currentUser->userId) {
                account = &acc;
                break;
            }
        }
        
        if(!account) {
            cout << "Account not found or access denied!\n";
            return;
        }
        
        vector<Content> contents = dataManager.loadContent();
        long long totalViews = 0;
        long long totalLikes = 0;
        int contentCount = 0;
        
        for(const auto& cont : contents) {
            if(cont.accountId == accountId) {
                totalViews += cont.views;
                totalLikes += cont.likes;
                contentCount++;
            }
        }
        
        cout << "\n========== ACCOUNT DETAILS ==========\n";
        cout << "Platform: " << account->platform << endl;
        cout << "Username: " << account->username << endl;
        cout << "Account ID: " << account->accountId << endl;
        cout << "Followers: " << account->followers << endl;
        cout << "Following: " << account->following << endl;
        cout << "Total Posts: " << account->totalPosts << endl;
        cout << "Engagement Rate: " << fixed << setprecision(2) << account->getEngagementRate() << "%" << endl;
        
        cout << "\n--- Content Summary ---\n";
        cout << "Total Content Pieces: " << contentCount << endl;
        cout << "Total Views (across all content): " << totalViews << endl;
        cout << "Total Likes (across all content): " << totalLikes << endl;
        cout << "=====================================\n";
    }
    
    void generateReportsMenu() {
        cout << "\n--- GENERATE REPORTS ---\n";
        cout << "1. Overall Report\n";
        cout << "2. Platform-Specific Report\n";
        cout << "3. Best Content Report\n";
        cout << "4. Back\n";
        
        int choice = getChoice("Enter choice: ", 1, 4);
        
        switch(choice) {
            case 1: generateOverallReport(); break;
            case 2: generatePlatformReport(); break;
            case 3: generateBestContentReport(); break;
            case 4: return;
        }
    }
    
    void generateOverallReport() {
        string filename = "overall_report_" + getDateForReport() + ".txt";
        string filepath = dataManager.getReportPath(filename);
        
        ofstream report(filepath);
        
        report << "========================================\n";
        report << "     OVERALL ANALYTICS REPORT\n";
        report << "========================================\n";
        report << "User: " << currentUser->username << endl;
        report << "Generated: " << getCurrentTimestamp() << endl;
        report << "========================================\n\n";
        
        vector<Account> accounts = dataManager.loadAccounts();
        vector<Content> contents = dataManager.loadContent();
        
        vector<Account> userAccounts;
        for(const auto& acc : accounts) {
            if(acc.userId == currentUser->userId) {
                userAccounts.push_back(acc);
            }
        }
        
        long long totalFollowers = 0;
        double totalEngagement = 0.0;
        int totalContent = 0;
        
        for(const auto& acc : userAccounts) {
            totalFollowers += acc.followers;
            totalEngagement += acc.getEngagementRate();
        }
        
        for(const auto& cont : contents) {
            for(const auto& acc : userAccounts) {
                if(cont.accountId == acc.accountId) {
                    totalContent++;
                    break;
                }
            }
        }
        
        report << "--- SUMMARY STATISTICS ---\n";
        report << "Total Accounts: " << userAccounts.size() << endl;
        report << "Total Followers: " << totalFollowers << endl;
        report << "Total Content: " << totalContent << endl;
        report << "Average Engagement Rate: " << fixed << setprecision(2) 
               << (userAccounts.empty() ? 0.0 : totalEngagement / userAccounts.size()) << "%" << endl;
        report << "\n";
        
        report << "--- PLATFORM DETAILS ---\n";
        for(const auto& acc : userAccounts) {
            report << "\nPlatform: " << acc.platform << endl;
            report << "Username: " << acc.username << endl;
            report << "Followers: " << acc.followers << endl;
            report << "Following: " << acc.following << endl;
            report << "Total Posts: " << acc.totalPosts << endl;
            report << "Engagement Rate: " << fixed << setprecision(2) << acc.getEngagementRate() << "%" << endl;
            
            long long contentViews = 0;
            long long contentLikes = 0;
            int contentCount = 0;
            
            for(const auto& cont : contents) {
                if(cont.accountId == acc.accountId) {
                    contentViews += cont.views;
                    contentLikes += cont.likes;
                    contentCount++;
                }
            }
            
            report << "Content Pieces: " << contentCount << endl;
            report << "Total Views: " << contentViews << endl;
            report << "Total Likes: " << contentLikes << endl;
            report << "-----------------------------------\n";
        }
        
        report << "\n========================================\n";
        report << "          END OF REPORT\n";
        report << "========================================\n";
        
        report.close();
        
        cout << "\nReport generated successfully!\n";
        cout << "Saved to: " << filepath << endl;
    }
    
    void generatePlatformReport() {
        string accountId = getStringInput("Enter Account ID: ");
        
        vector<Account> accounts = dataManager.loadAccounts();
        Account* account = nullptr;
        
        for(auto& acc : accounts) {
            if(acc.accountId == accountId && acc.userId == currentUser->userId) {
                account = &acc;
                break;
            }
        }
        
        if(!account) {
            cout << "Account not found or access denied!\n";
            return;
        }
        
        string filename = account->platform + "_report_" + getDateForReport() + ".txt";
        string filepath = dataManager.getReportPath(filename);
        
        ofstream report(filepath);
        
        report << "========================================\n";
        report << "   " << account->platform << " ANALYTICS REPORT\n";
        report << "========================================\n";
        report << "Username: " << account->username << endl;
        report << "Generated: " << getCurrentTimestamp() << endl;
        report << "========================================\n\n";
        
        report << "--- ACCOUNT STATISTICS ---\n";
        report << "Followers: " << account->followers << endl;
        report << "Following: " << account->following << endl;
        report << "Total Posts: " << account->totalPosts << endl;
        report << "Engagement Rate: " << fixed << setprecision(2) << account->getEngagementRate() << "%" << endl;
        
        if(account->platform == "YouTube") {
            report << "Total Views: " << account->extra1 << endl;
        } else if(account->platform == "Instagram") {
            report << "Total Reels: " << account->extra1 << endl;
            report << "Reel Views: " << account->extra2 << endl;
            report << "Total Likes: " << account->extra3 << endl;
        } else if(account->platform == "Twitter") {
            report << "Total Impressions: " << account->extra1 << endl;
            report << "Total Retweets: " << account->extra2 << endl;
        } else if(account->platform == "Facebook") {
            report << "Total Reach: " << account->extra1 << endl;
            report << "Total Shares: " << account->extra2 << endl;
            report << "Total Comments: " << account->extra3 << endl;
        }
        
        report << "\n--- CONTENT PERFORMANCE ---\n";
        
        vector<Content> contents = dataManager.loadContent();
        vector<Content> accountContent;
        
        for(const auto& cont : contents) {
            if(cont.accountId == accountId) {
                accountContent.push_back(cont);
            }
        }
        
        sort(accountContent.begin(), accountContent.end(), 
             [](const Content& a, const Content& b) {
                 return a.getEngagementRate() > b.getEngagementRate();
             });
        
        report << "Total Content Count: " << accountContent.size() << endl;
        report << "\nTop 10 Performing Content:\n";
        
        int limit = min(10, (int)accountContent.size());
        for(int i = 0; i < limit; i++) {
            const Content& cont = accountContent[i];
            report << "\n#" << (i+1) << " - " << cont.contentType << endl;
            report << "Title: " << cont.title << endl;
            report << "Engagement Rate: " << fixed << setprecision(2) << cont.getEngagementRate() << "%" << endl;
            report << "Views: " << cont.views << endl;
            report << "Likes: " << cont.likes << endl;
            report << "Comments: " << cont.comments << endl;
            report << "Shares: " << cont.shares << endl;
        }
        
        report << "\n========================================\n";
        report << "          END OF REPORT\n";
        report << "========================================\n";
        
        report.close();
        
        cout << "\nReport generated successfully!\n";
        cout << "Saved to: " << filepath << endl;
    }
    
    void generateBestContentReport() {
        string filename = "best_content_report_" + getDateForReport() + ".txt";
        string filepath = dataManager.getReportPath(filename);
        
        ofstream report(filepath);
        
        report << "========================================\n";
        report << "     BEST CONTENT REPORT\n";
        report << "========================================\n";
        report << "User: " << currentUser->username << endl;
        report << "Generated: " << getCurrentTimestamp() << endl;
        report << "========================================\n\n";
        
        vector<Account> accounts = dataManager.loadAccounts();
        vector<Content> contents = dataManager.loadContent();
        
        for(const auto& acc : accounts) {
            if(acc.userId != currentUser->userId) continue;
            
            vector<Content> accountContent;
            for(const auto& cont : contents) {
                if(cont.accountId == acc.accountId) {
                    accountContent.push_back(cont);
                }
            }
            
            if(accountContent.empty()) continue;
            
            sort(accountContent.begin(), accountContent.end(), 
                 [](const Content& a, const Content& b) {
                     return a.getEngagementRate() > b.getEngagementRate();
                 });
            
            const Content& best = accountContent[0];
            
            report << "Platform: " << acc.platform << endl;
            report << "Account: " << acc.username << endl;
            report << "Best Content: " << best.contentType << endl;
            report << "Title: " << best.title << endl;
            report << "Views/Impressions: " << best.views << endl;
            report << "Likes: " << best.likes << endl;
            report << "Comments: " << best.comments << endl;
            report << "Shares: " << best.shares << endl;
            report << "Engagement Rate: " << fixed << setprecision(2) << best.getEngagementRate() << "%" << endl;
            report << "-----------------------------------\n\n";
        }
        
        report << "========================================\n";
        report << "          END OF REPORT\n";
        report << "========================================\n";
        
        report.close();
        
        cout << "\nReport generated successfully!\n";
        cout << "Saved to: " << filepath << endl;
    }
};

int main() {
    SocialMediaAnalytics app;
    app.run();
    return 0;
}