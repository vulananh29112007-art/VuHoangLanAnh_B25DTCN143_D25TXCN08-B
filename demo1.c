#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* ===== ENUM TRANG THAI ===== */
enum Status {
    DANG_LAM,
    HOAN_THANH,
    KHONG_HOAN_THANH
};

/* ===== CLASS WORK ===== */
class Work {
private:
    static int idCounter;
    int id;
    string content;
    double duration;
    string date;
    Status status;

public:
    Work() {}

    Work(const string& content, double duration, const string& date)
        : content(content), duration(duration), date(date), status(DANG_LAM) {
        id = ++idCounter;
    }

    int getId() const { return id; }
    Status getStatus() const { return status; }

    void setContent(const string& content) {
        this->content = content;
    }

    bool changeStatus(Status newStatus) {
        if (status != DANG_LAM) return false;
        status = newStatus;
        return true;
    }

    string statusToString() const {
        switch (status) {
            case DANG_LAM: return "Dang lam";
            case HOAN_THANH: return "Hoan thanh";
            default: return "Ko hoan thanh";
        }
    }

    void display() const {
        cout << "ID: " << id
             << " | Noi dung: " << content
             << " | Gio: " << duration
             << " | Ngay: " << date
             << " | Trang thai: " << statusToString()
             << endl;
    }
};

int Work::idCounter = 0;

/* ===== CLASS WORK MANAGER ===== */
class WorkManager {
private:
    vector<Work> listWork;

public:
    void showList() const {
        if (listWork.empty()) {
            cout << "Danh sach trong!\n";
            return;
        }
        for (const auto& w : listWork)
            w.display();
    }

    void addWork() {
        string content, date;
        double duration;

        cin.ignore();
        cout << "Nhap noi dung CV: ";
        getline(cin, content);

        cout << "Nhap thoi gian (gio): ";
        cin >> duration;
        cin.ignore();

        cout << "Nhap ngay tao (dd/mm/yyyy): ";
        getline(cin, date);

        listWork.emplace_back(content, duration, date);
        cout << "-> Them thanh cong!\n";
    }

    void updateWorkContent() {
        int id;
        cout << "Nhap ID can sua: ";
        cin >> id;
        cin.ignore();

        for (auto& w : listWork) {
            if (w.getId() == id) {
                string newContent;
                cout << "Nhap noi dung moi: ";
                getline(cin, newContent);
                w.setContent(newContent);
                cout << "-> Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "-> Khong tim thay ID!\n";
    }

    void changeStatus() {
        int id, choice;
        cout << "Nhap ID: ";
        cin >> id;

        for (auto& w : listWork) {
            if (w.getId() == id) {
                cout << "1. Hoan thanh\n2. Ko hoan thanh\nChon: ";
                cin >> choice;

                Status st = (choice == 1) ? HOAN_THANH : KHONG_HOAN_THANH;
                if (w.changeStatus(st))
                    cout << "-> Doi trang thai thanh cong!\n";
                else
                    cout << "-> Chi doi trang thai khi Dang lam!\n";
                return;
            }
        }
        cout << "-> Khong tim thay ID!\n";
    }

    void filterByStatus() const {
        int choice;
        cout << "Loc (1-Dang lam, 2-Hoan thanh, 3-Ko hoan thanh): ";
        cin >> choice;

        Status st = (Status)(choice - 1);
        bool found = false;

        for (const auto& w : listWork) {
            if (w.getStatus() == st) {
                w.display();
                found = true;
            }
        }
        if (!found) cout << "Khong co ket qua!\n";
    }
};

/* ===== MAIN ===== */
int main() {
    WorkManager manager;
    int choice;

    do {
        cout << "\n----- MENU -----\n";
        cout << "1. Hien thi danh sach\n";
        cout << "2. Them cong viec\n";
        cout << "3. Cap nhat noi dung\n";
        cout << "4. Chuyen trang thai\n";
        cout << "5. Loc theo trang thai\n";
        cout << "6. Thoat\n";
        cout << "Chon: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.showList(); break;
            case 2: manager.addWork(); break;
            case 3: manager.updateWorkContent(); break;
            case 4: manager.changeStatus(); break;
            case 5: manager.filterByStatus(); break;
            case 6: cout << "Tam biet!\n"; break;
            default: cout << "Lua chon sai!\n";
        }
    } while (choice != 6);

    return 0;
}

