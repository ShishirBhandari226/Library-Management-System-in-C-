/*
 * ============================================================
 *   LIBRARY MANAGEMENT SYSTEM
 *   Technologies : C++17 | File Handling | OOP
 *   Features     : Add/Search/Delete books, Borrow/Return,
 *                  Persistent storage via CSV files,
 *                  Inheritance, Encapsulation, Polymorphism
 * ============================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <stdexcept>
#include <limits>

// ─────────────────────────────────────────────
//  UTILITY HELPERS
// ─────────────────────────────────────────────
namespace Utils {
    std::string trim(const std::string& s) {
        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end   = s.find_last_not_of (" \t\r\n");
        return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
    }

    std::string currentDate() {
        std::time_t t = std::time(nullptr);
        char buf[11];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d", std::localtime(&t));
        return std::string(buf);
    }

    void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void pauseScreen() {
        std::cout << "\n  Press ENTER to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }

    int readInt(const std::string& prompt, int lo, int hi) {
        int val;
        while (true) {
            std::cout << prompt;
            if (std::cin >> val && val >= lo && val <= hi) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return val;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "  [!] Please enter a number between " << lo << " and " << hi << ".\n";
        }
    }

    std::string readLine(const std::string& prompt) {
        std::string s;
        std::cout << prompt;
        std::getline(std::cin, s);
        return trim(s);
    }
}

// ─────────────────────────────────────────────
//  BASE CLASS : Item
// ─────────────────────────────────────────────
class Item {
protected:
    std::string id;
    std::string title;
    std::string category;   // "Book" | "Magazine" | "Journal"
    bool        available;

public:
    Item() : available(true) {}
    Item(const std::string& id, const std::string& title,
         const std::string& category, bool available = true)
        : id(id), title(title), category(category), available(available) {}

    virtual ~Item() = default;

    // Getters
    std::string getId()       const { return id; }
    std::string getTitle()    const { return title; }
    std::string getCategory() const { return category; }
    bool        isAvailable() const { return available; }

    // Setters
    void setAvailable(bool v) { available = v; }

    // Pure virtuals implemented by subclasses
    virtual void display()                   const = 0;
    virtual std::string serialize()          const = 0;
    virtual std::string getExtraInfo()       const = 0;
};

// ─────────────────────────────────────────────
//  DERIVED CLASS : Book
// ─────────────────────────────────────────────
class Book : public Item {
    std::string author;
    std::string isbn;
    int         year;
    int         totalCopies;
    int         availableCopies;

public:
    Book() : Item(), year(0), totalCopies(1), availableCopies(1) {}

    Book(const std::string& id, const std::string& title,
         const std::string& author, const std::string& isbn,
         int year, int copies, int availCopies, bool avail = true)
        : Item(id, title, "Book", avail),
          author(author), isbn(isbn), year(year),
          totalCopies(copies), availableCopies(availCopies) {}

    std::string getAuthor()         const { return author; }
    std::string getIsbn()           const { return isbn; }
    int         getYear()           const { return year; }
    int         getTotalCopies()    const { return totalCopies; }
    int         getAvailableCopies()const { return availableCopies; }

    void borrowCopy()  { if (availableCopies > 0) { --availableCopies; if (availableCopies == 0) available = false; } }
    void returnCopy()  { if (availableCopies < totalCopies) { ++availableCopies; available = true; } }

    std::string getExtraInfo() const override {
        return "Author: " + author + "  |  ISBN: " + isbn +
               "  |  Year: " + std::to_string(year) +
               "  |  Copies: " + std::to_string(availableCopies) +
               "/" + std::to_string(totalCopies);
    }

    void display() const override {
        std::cout
            << "  ID       : " << id           << "\n"
            << "  Title    : " << title         << "\n"
            << "  Author   : " << author        << "\n"
            << "  ISBN     : " << isbn          << "\n"
            << "  Year     : " << year          << "\n"
            << "  Copies   : " << availableCopies << "/" << totalCopies
            << "  Status   : " << (available ? "Available" : "Unavailable") << "\n";
    }

    // Format: Book|id|title|author|isbn|year|totalCopies|availableCopies|available
    std::string serialize() const override {
        return "Book|" + id + "|" + title + "|" + author + "|" + isbn + "|" +
               std::to_string(year) + "|" + std::to_string(totalCopies) + "|" +
               std::to_string(availableCopies) + "|" + (available ? "1" : "0");
    }
};

// ─────────────────────────────────────────────
//  DERIVED CLASS : Magazine
// ─────────────────────────────────────────────
class Magazine : public Item {
    std::string publisher;
    std::string issueDate;

public:
    Magazine() : Item() {}
    Magazine(const std::string& id, const std::string& title,
             const std::string& publisher, const std::string& issueDate,
             bool avail = true)
        : Item(id, title, "Magazine", avail),
          publisher(publisher), issueDate(issueDate) {}

    std::string getPublisher() const { return publisher; }
    std::string getIssueDate() const { return issueDate; }

    std::string getExtraInfo() const override {
        return "Publisher: " + publisher + "  |  Issue: " + issueDate;
    }

    void display() const override {
        std::cout
            << "  ID        : " << id         << "\n"
            << "  Title     : " << title       << "\n"
            << "  Publisher : " << publisher   << "\n"
            << "  Issue     : " << issueDate   << "\n"
            << "  Status    : " << (available ? "Available" : "Borrowed") << "\n";
    }

    // Format: Magazine|id|title|publisher|issueDate|available
    std::string serialize() const override {
        return "Magazine|" + id + "|" + title + "|" + publisher + "|" +
               issueDate + "|" + (available ? "1" : "0");
    }
};

// ─────────────────────────────────────────────
//  BORROW RECORD
// ─────────────────────────────────────────────
struct BorrowRecord {
    std::string recordId;
    std::string memberId;
    std::string memberName;
    std::string itemId;
    std::string itemTitle;
    std::string borrowDate;
    std::string dueDate;
    bool        returned;
    std::string returnDate;

    std::string serialize() const {
        return recordId + "|" + memberId + "|" + memberName + "|" +
               itemId + "|" + itemTitle + "|" + borrowDate + "|" +
               dueDate + "|" + (returned ? "1" : "0") + "|" + returnDate;
    }
};

// ─────────────────────────────────────────────
//  MEMBER CLASS
// ─────────────────────────────────────────────
class Member {
    std::string memberId;
    std::string name;
    std::string phone;
    std::string email;
    int         borrowedCount;

public:
    Member() : borrowedCount(0) {}
    Member(const std::string& id, const std::string& name,
           const std::string& phone, const std::string& email, int borrowed = 0)
        : memberId(id), name(name), phone(phone), email(email), borrowedCount(borrowed) {}

    std::string getMemberId()    const { return memberId; }
    std::string getName()        const { return name; }
    std::string getPhone()       const { return phone; }
    std::string getEmail()       const { return email; }
    int         getBorrowedCount()const { return borrowedCount; }

    void incrementBorrowed() { ++borrowedCount; }
    void decrementBorrowed() { if (borrowedCount > 0) --borrowedCount; }

    void display() const {
        std::cout
            << "  ID       : " << memberId     << "\n"
            << "  Name     : " << name         << "\n"
            << "  Phone    : " << phone        << "\n"
            << "  Email    : " << email        << "\n"
            << "  Borrowed : " << borrowedCount << " item(s)\n";
    }

    // Format: memberId|name|phone|email|borrowedCount
    std::string serialize() const {
        return memberId + "|" + name + "|" + phone + "|" + email + "|" +
               std::to_string(borrowedCount);
    }
};

// ─────────────────────────────────────────────
//  FILE HANDLER (encapsulates all I/O)
// ─────────────────────────────────────────────
class FileHandler {
    std::string booksFile;
    std::string membersFile;
    std::string recordsFile;

public:
    FileHandler(const std::string& bf = "books.dat",
                const std::string& mf = "members.dat",
                const std::string& rf = "records.dat")
        : booksFile(bf), membersFile(mf), recordsFile(rf) {}

    // ── Books ──────────────────────────────
    void saveBooks(const std::vector<Item*>& items) {
        std::ofstream f(booksFile);
        for (const auto* item : items)
            f << item->serialize() << "\n";
    }

    std::vector<Item*> loadBooks() {
        std::vector<Item*> items;
        std::ifstream f(booksFile);
        if (!f) return items;
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string type; std::getline(ss, type, '|');
            if (type == "Book") {
                std::string id, title, author, isbn, yearS, totS, availS, avS;
                std::getline(ss, id,     '|');
                std::getline(ss, title,  '|');
                std::getline(ss, author, '|');
                std::getline(ss, isbn,   '|');
                std::getline(ss, yearS,  '|');
                std::getline(ss, totS,   '|');
                std::getline(ss, availS, '|');
                std::getline(ss, avS,    '|');
                items.push_back(new Book(id, title, author, isbn,
                    std::stoi(yearS), std::stoi(totS),
                    std::stoi(availS), avS == "1"));
            } else if (type == "Magazine") {
                std::string id, title, pub, issue, avS;
                std::getline(ss, id,    '|');
                std::getline(ss, title, '|');
                std::getline(ss, pub,   '|');
                std::getline(ss, issue, '|');
                std::getline(ss, avS,   '|');
                items.push_back(new Magazine(id, title, pub, issue, avS == "1"));
            }
        }
        return items;
    }

    // ── Members ────────────────────────────
    void saveMembers(const std::vector<Member>& members) {
        std::ofstream f(membersFile);
        for (const auto& m : members) f << m.serialize() << "\n";
    }

    std::vector<Member> loadMembers() {
        std::vector<Member> members;
        std::ifstream f(membersFile);
        if (!f) return members;
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            std::string id, name, phone, email, borS;
            std::getline(ss, id,    '|');
            std::getline(ss, name,  '|');
            std::getline(ss, phone, '|');
            std::getline(ss, email, '|');
            std::getline(ss, borS,  '|');
            members.emplace_back(id, name, phone, email, std::stoi(borS));
        }
        return members;
    }

    // ── Borrow Records ─────────────────────
    void saveRecords(const std::vector<BorrowRecord>& records) {
        std::ofstream f(recordsFile);
        for (const auto& r : records) f << r.serialize() << "\n";
    }

    std::vector<BorrowRecord> loadRecords() {
        std::vector<BorrowRecord> records;
        std::ifstream f(recordsFile);
        if (!f) return records;
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::istringstream ss(line);
            BorrowRecord r;
            std::string retS;
            std::getline(ss, r.recordId,   '|');
            std::getline(ss, r.memberId,   '|');
            std::getline(ss, r.memberName, '|');
            std::getline(ss, r.itemId,     '|');
            std::getline(ss, r.itemTitle,  '|');
            std::getline(ss, r.borrowDate, '|');
            std::getline(ss, r.dueDate,    '|');
            std::getline(ss, retS,         '|');
            std::getline(ss, r.returnDate, '|');
            r.returned = (retS == "1");
            records.push_back(r);
        }
        return records;
    }
};

// ─────────────────────────────────────────────
//  LIBRARY CLASS  (core logic)
// ─────────────────────────────────────────────
class Library {
    std::vector<Item*>        items;
    std::vector<Member>       members;
    std::vector<BorrowRecord> records;
    FileHandler               fh;

    // ID generators
    std::string nextItemId() {
        return "ITM" + std::to_string(items.size() + 1001);
    }
    std::string nextMemberId() {
        return "MBR" + std::to_string(members.size() + 1001);
    }
    std::string nextRecordId() {
        return "REC" + std::to_string(records.size() + 1001);
    }

    Item* findItem(const std::string& id) {
        for (auto* it : items)
            if (it->getId() == id) return it;
        return nullptr;
    }

    Member* findMember(const std::string& id) {
        for (auto& m : members)
            if (m.getMemberId() == id) return &m;
        return nullptr;
    }

public:
    Library() {
        items   = fh.loadBooks();
        members = fh.loadMembers();
        records = fh.loadRecords();
    }

    ~Library() {
        for (auto* it : items) delete it;
    }

    void save() {
        fh.saveBooks(items);
        fh.saveMembers(members);
        fh.saveRecords(records);
    }

    // ═══════════════════════════════════════
    //  BOOK MANAGEMENT
    // ═══════════════════════════════════════
    void addBook() {
        std::cout << "\n  ─── Add New Book ───\n";
        std::string title  = Utils::readLine("  Title   : ");
        std::string author = Utils::readLine("  Author  : ");
        std::string isbn   = Utils::readLine("  ISBN    : ");
        int year   = Utils::readInt("  Year    : ", 1000, 2100);
        int copies = Utils::readInt("  Copies  : ", 1, 100);

        items.push_back(new Book(nextItemId(), title, author, isbn,
                                  year, copies, copies));
        save();
        std::cout << "  [✓] Book added successfully.\n";
    }

    void addMagazine() {
        std::cout << "\n  ─── Add New Magazine ───\n";
        std::string title = Utils::readLine("  Title     : ");
        std::string pub   = Utils::readLine("  Publisher : ");
        std::string issue = Utils::readLine("  Issue Date: ");

        items.push_back(new Magazine(nextItemId(), title, pub, issue));
        save();
        std::cout << "  [✓] Magazine added successfully.\n";
    }

    void listAllItems() {
        if (items.empty()) {
            std::cout << "\n  No items in the library.\n";
            return;
        }
        std::cout << "\n  ══════════════════════════════════════════\n";
        std::cout << "   ALL LIBRARY ITEMS (" << items.size() << ")\n";
        std::cout << "  ══════════════════════════════════════════\n";
        for (const auto* it : items) {
            std::cout << "  ──────────────────────────────────────────\n";
            it->display();
        }
        std::cout << "  ══════════════════════════════════════════\n";
    }

    void searchItems() {
        std::string query = Utils::readLine("\n  Search (title/author/ID): ");
        std::string q = query;
        std::transform(q.begin(), q.end(), q.begin(), ::tolower);

        int found = 0;
        for (const auto* it : items) {
            std::string t = it->getTitle();
            std::transform(t.begin(), t.end(), t.begin(), ::tolower);
            std::string id = it->getId();
            std::transform(id.begin(), id.end(), id.begin(), ::tolower);
            std::string extra = it->getExtraInfo();
            std::transform(extra.begin(), extra.end(), extra.begin(), ::tolower);

            if (t.find(q) != std::string::npos ||
                id.find(q) != std::string::npos ||
                extra.find(q) != std::string::npos) {
                std::cout << "\n";
                it->display();
                ++found;
            }
        }
        if (found == 0)
            std::cout << "  [!] No items matched \"" << query << "\".\n";
        else
            std::cout << "\n  [✓] " << found << " result(s) found.\n";
    }

    void deleteItem() {
        std::string id = Utils::readLine("\n  Enter Item ID to delete: ");
        auto it = std::find_if(items.begin(), items.end(),
                    [&](Item* x){ return x->getId() == id; });
        if (it == items.end()) {
            std::cout << "  [!] Item not found.\n"; return;
        }
        // Check not currently borrowed
        for (const auto& r : records)
            if (r.itemId == id && !r.returned) {
                std::cout << "  [!] Cannot delete — item is currently borrowed.\n";
                return;
            }
        delete *it;
        items.erase(it);
        save();
        std::cout << "  [✓] Item deleted.\n";
    }

    // ═══════════════════════════════════════
    //  MEMBER MANAGEMENT
    // ═══════════════════════════════════════
    void addMember() {
        std::cout << "\n  ─── Register New Member ───\n";
        std::string name  = Utils::readLine("  Name  : ");
        std::string phone = Utils::readLine("  Phone : ");
        std::string email = Utils::readLine("  Email : ");

        members.emplace_back(nextMemberId(), name, phone, email);
        save();
        std::cout << "  [✓] Member registered. ID: " << members.back().getMemberId() << "\n";
    }

    void listMembers() {
        if (members.empty()) {
            std::cout << "\n  No members registered.\n"; return;
        }
        std::cout << "\n  ══════════════════════════════════════════\n";
        std::cout << "   MEMBERS (" << members.size() << ")\n";
        std::cout << "  ══════════════════════════════════════════\n";
        for (const auto& m : members) {
            std::cout << "  ──────────────────────────────────────────\n";
            m.display();
        }
        std::cout << "  ══════════════════════════════════════════\n";
    }

    void deleteMember() {
        std::string id = Utils::readLine("\n  Enter Member ID to delete: ");
        // Check no active borrows
        for (const auto& r : records)
            if (r.memberId == id && !r.returned) {
                std::cout << "  [!] Member has unreturned items. Cannot delete.\n";
                return;
            }
        auto it = std::find_if(members.begin(), members.end(),
                    [&](const Member& m){ return m.getMemberId() == id; });
        if (it == members.end()) {
            std::cout << "  [!] Member not found.\n"; return;
        }
        members.erase(it);
        save();
        std::cout << "  [✓] Member deleted.\n";
    }

    // ═══════════════════════════════════════
    //  BORROW / RETURN
    // ═══════════════════════════════════════
    void borrowItem() {
        std::cout << "\n  ─── Borrow Item ───\n";
        std::string memberId = Utils::readLine("  Member ID : ");
        Member* member = findMember(memberId);
        if (!member) { std::cout << "  [!] Member not found.\n"; return; }
        if (member->getBorrowedCount() >= 5) {
            std::cout << "  [!] Member has reached the borrow limit (5).\n"; return;
        }

        std::string itemId = Utils::readLine("  Item ID   : ");
        Item* item = findItem(itemId);
        if (!item) { std::cout << "  [!] Item not found.\n"; return; }
        if (!item->isAvailable()) {
            std::cout << "  [!] Item is not available.\n"; return;
        }

        // Calculate due date (14 days)
        std::time_t now = std::time(nullptr) + 14 * 86400;
        char buf[11];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d", std::localtime(&now));

        BorrowRecord rec;
        rec.recordId   = nextRecordId();
        rec.memberId   = memberId;
        rec.memberName = member->getName();
        rec.itemId     = itemId;
        rec.itemTitle  = item->getTitle();
        rec.borrowDate = Utils::currentDate();
        rec.dueDate    = std::string(buf);
        rec.returned   = false;
        rec.returnDate = "";

        // Update item availability
        if (auto* book = dynamic_cast<Book*>(item))
            book->borrowCopy();
        else
            item->setAvailable(false);

        member->incrementBorrowed();
        records.push_back(rec);
        save();

        std::cout << "  [✓] Borrowed successfully!\n"
                  << "  Record ID : " << rec.recordId << "\n"
                  << "  Due Date  : " << rec.dueDate   << "\n";
    }

    void returnItem() {
        std::cout << "\n  ─── Return Item ───\n";
        std::string recordId = Utils::readLine("  Record ID : ");

        auto it = std::find_if(records.begin(), records.end(),
                    [&](const BorrowRecord& r){ return r.recordId == recordId; });
        if (it == records.end()) {
            std::cout << "  [!] Record not found.\n"; return;
        }
        if (it->returned) {
            std::cout << "  [!] Item already returned.\n"; return;
        }

        it->returned   = true;
        it->returnDate = Utils::currentDate();

        // Update item availability
        Item* item = findItem(it->itemId);
        if (item) {
            if (auto* book = dynamic_cast<Book*>(item))
                book->returnCopy();
            else
                item->setAvailable(true);
        }

        Member* member = findMember(it->memberId);
        if (member) member->decrementBorrowed();

        save();
        std::cout << "  [✓] Item returned successfully on " << it->returnDate << ".\n";
    }

    void viewBorrowRecords() {
        bool showAll = Utils::readInt("\n  Show: 1=All  2=Active only: ", 1, 2) == 1;
        bool any = false;
        std::cout << "\n  ══════════════════════════════════════════\n";
        for (const auto& r : records) {
            if (!showAll && r.returned) continue;
            any = true;
            std::cout << "  Record  : " << r.recordId   << "\n"
                      << "  Member  : " << r.memberName << " (" << r.memberId << ")\n"
                      << "  Item    : " << r.itemTitle  << " (" << r.itemId  << ")\n"
                      << "  Borrowed: " << r.borrowDate << "  Due: " << r.dueDate << "\n"
                      << "  Status  : " << (r.returned
                            ? "Returned on " + r.returnDate
                            : "Active") << "\n"
                      << "  ──────────────────────────────────────────\n";
        }
        if (!any) std::cout << "  No records found.\n";
        std::cout << "  ══════════════════════════════════════════\n";
    }

    // ═══════════════════════════════════════
    //  STATS / DASHBOARD
    // ═══════════════════════════════════════
    void showStats() {
        int totalBooks = 0, totalMags = 0, totalAvail = 0, activeBorrows = 0;
        for (const auto* it : items) {
            if (it->getCategory() == "Book")     ++totalBooks;
            else                                  ++totalMags;
            if (it->isAvailable())               ++totalAvail;
        }
        for (const auto& r : records)
            if (!r.returned) ++activeBorrows;

        std::cout << "\n  ╔══════════════════════════════════════════╗\n"
                  << "  ║           LIBRARY DASHBOARD              ║\n"
                  << "  ╠══════════════════════════════════════════╣\n"
                  << "  ║  Total Items     : " << std::setw(5) << items.size()      << "                    ║\n"
                  << "  ║  Books           : " << std::setw(5) << totalBooks        << "                    ║\n"
                  << "  ║  Magazines       : " << std::setw(5) << totalMags         << "                    ║\n"
                  << "  ║  Available Items : " << std::setw(5) << totalAvail        << "                    ║\n"
                  << "  ║  Members         : " << std::setw(5) << members.size()    << "                    ║\n"
                  << "  ║  Active Borrows  : " << std::setw(5) << activeBorrows     << "                    ║\n"
                  << "  ║  Total Records   : " << std::setw(5) << records.size()    << "                    ║\n"
                  << "  ╚══════════════════════════════════════════╝\n";
    }
};

// ─────────────────────────────────────────────
//  MENUS
// ─────────────────────────────────────────────
void printBanner() {
    std::cout <<
        "\n"
        "  ╔══════════════════════════════════════════╗\n"
        "  ║      LIBRARY MANAGEMENT SYSTEM           ║\n"
        "  ║      C++ | OOP | File Handling           ║\n"
        "  ╚══════════════════════════════════════════╝\n";
}

void catalogMenu(Library& lib) {
    bool back = false;
    while (!back) {
        std::cout << "\n  ── Catalog ──────────────────────────\n"
                  << "  1. Add Book\n"
                  << "  2. Add Magazine\n"
                  << "  3. List All Items\n"
                  << "  4. Search Items\n"
                  << "  5. Delete Item\n"
                  << "  0. Back\n";
        int ch = Utils::readInt("  Choice: ", 0, 5);
        switch (ch) {
            case 1: lib.addBook();     break;
            case 2: lib.addMagazine(); break;
            case 3: lib.listAllItems();break;
            case 4: lib.searchItems(); break;
            case 5: lib.deleteItem();  break;
            case 0: back = true;       break;
        }
        if (ch != 0) Utils::pauseScreen();
    }
}

void memberMenu(Library& lib) {
    bool back = false;
    while (!back) {
        std::cout << "\n  ── Members ──────────────────────────\n"
                  << "  1. Register Member\n"
                  << "  2. List All Members\n"
                  << "  3. Delete Member\n"
                  << "  0. Back\n";
        int ch = Utils::readInt("  Choice: ", 0, 3);
        switch (ch) {
            case 1: lib.addMember();    break;
            case 2: lib.listMembers();  break;
            case 3: lib.deleteMember(); break;
            case 0: back = true;        break;
        }
        if (ch != 0) Utils::pauseScreen();
    }
}

void circulationMenu(Library& lib) {
    bool back = false;
    while (!back) {
        std::cout << "\n  ── Circulation ──────────────────────\n"
                  << "  1. Borrow Item\n"
                  << "  2. Return Item\n"
                  << "  3. View Borrow Records\n"
                  << "  0. Back\n";
        int ch = Utils::readInt("  Choice: ", 0, 3);
        switch (ch) {
            case 1: lib.borrowItem();        break;
            case 2: lib.returnItem();        break;
            case 3: lib.viewBorrowRecords(); break;
            case 0: back = true;             break;
        }
        if (ch != 0) Utils::pauseScreen();
    }
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main() {
    Library lib;
    bool running = true;

    while (running) {
        Utils::clearScreen();
        printBanner();
        lib.showStats();
        std::cout << "\n  ── Main Menu ────────────────────────\n"
                  << "  1. Catalog Management\n"
                  << "  2. Member Management\n"
                  << "  3. Circulation (Borrow / Return)\n"
                  << "  0. Exit\n";
        int ch = Utils::readInt("  Choice: ", 0, 3);
        switch (ch) {
            case 1: catalogMenu(lib);     break;
            case 2: memberMenu(lib);      break;
            case 3: circulationMenu(lib); break;
            case 0: running = false;      break;
        }
    }

    std::cout << "\n  Thank you for using the Library System. Goodbye!\n\n";
    return 0;
}
