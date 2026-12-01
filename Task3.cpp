#include <iostream>
#include <string>
using namespace std;

class Gradebook {
private:
    string courseName;
    string names[10];
    int marks[10];
    int count;

public:
    Gradebook(string course) {
        courseName = course;
        count = 0;
    }

    bool addStudent(string name, int m) {
        if (count >= 10 || m < 0 || m > 100) return false;
        names[count] = name;
        marks[count] = m;
        count++;
        return true;
    }

    string getCourseName() const { return courseName; }
    int getCount() const { return count; }
    string getName(int i) const { return names[i]; }
    int getMarks(int i) const { return marks[i]; }

    double average() const {
        if (count == 0) return 0;
        int sum = 0;
        for (int i = 0; i < count; i++) {
            sum += marks[i];
        }
        return (double)sum / count;
    }

    int topIndex() const {
        int top = 0;
        for (int i = 1; i < count; i++) {
            if (marks[i] > marks[top]) {
                top = i;
            }
        }
        return top;
    }
};

class ReportView {
public:
    virtual void showReport(const Gradebook& gb) = 0;
    virtual ~ReportView() {}
};

class TableView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << "--- " << gb.getCourseName() << " (table) ---" << endl;
        for (int i = 0; i < gb.getCount(); i++) {
            cout << gb.getName(i) << " : " << gb.getMarks(i) << endl;
        }
    }
};

class ChartView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << "--- " << gb.getCourseName() << " (chart, * = 10 marks) ---" << endl;
        for (int i = 0; i < gb.getCount(); i++) {
            cout << gb.getName(i) << " : ";
            int stars = gb.getMarks(i) / 10;
            for (int s = 0; s < stars; s++) {
                cout << "*";
            }
            cout << endl;
        }
    }
};

class SummaryView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << "--- " << gb.getCourseName() << " (summary) ---" << endl;
        cout << "Students: " << gb.getCount() << endl;
        cout << "Average : " << gb.average() << endl;
        if (gb.getCount() > 0) {
            cout << "Top     : " << gb.getName(gb.topIndex()) << endl;
        }
    }
};

class GradeView : public ReportView {
public:
    void showReport(const Gradebook& gb) override {
        cout << "--- " << gb.getCourseName() << " (grades) ---" << endl;
        for (int i = 0; i < gb.getCount(); i++) {
            int m = gb.getMarks(i);
            char g = 'F';
            if (m >= 80) g = 'A';
            else if (m >= 70) g = 'B';
            else if (m >= 60) g = 'C';
            cout << gb.getName(i) << " : " << g << endl;
        }
    }
};

class ReportController {
private:
    Gradebook& model;
    ReportView* view;

public:
    ReportController(Gradebook& m) : model(m), view(nullptr) {}

    void setView(ReportView* v) {
        view = v;
    }

    void show() {
        if (view == nullptr) {
            cout << "No view selected" << endl;
        } else {
            view->showReport(model);
        }
    }
};

int main() {
    Gradebook gb("OOP");
    gb.addStudent("Ali", 78);
    gb.addStudent("Sara", 91);
    gb.addStudent("Omar", 55);
    gb.addStudent("Hina", 66);

    ReportController controller(gb);
    controller.show();

    TableView tv;
    ChartView cv;
    SummaryView sv;
    GradeView gv;

    ReportView* views[4] = { &tv, &cv, &sv, &gv };
    for (int i = 0; i < 4; i++) {
        controller.setView(views[i]);
        controller.show();
    }

    return 0;
}