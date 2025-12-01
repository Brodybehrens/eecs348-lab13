#include <iostream>
#include <vector>
#include <string>

/*
EECS 348 Lab 13: Debugging and Testing
Name: Brody Behrens
KU ID: 3166217

1. Is there a fault in the program? If so, locate it and explain.
Yes. The for-loop starts at index 1 instead of 0:
    for (int i = 1; i < attendance_records.size(); ++i)
Because of this, the first lecture (attendance_records[0]) is never checked.
If the student is absent for the first lecture, that absence is ignored, which
can cause an incorrect absence count and incorrect final result.

2. Define a test case that does not execute the fault.
It is impossible to define a valid test case (with 10 attendance values) that
does not execute the fault. The fault is in the loop header:
    for (int i = 1; i < attendance_records.size(); ++i)
For any input of length 10, this loop is always executed, so the faulty
statement always runs. Therefore there is no test case with 10 values that
avoids executing the fault.

3. Test case that executes the fault but does not result in an error state.
Attendance record: [1, 0, 0, 1, 1, 1, 1, 1, 1, 1]
True number of absences = 2 (indices 1 and 2).
Expected output: false (the student should pass).
Actual output: false.
 The fault is executed, but since the first element is 1 (present),
skipping it does not change the internal absent_count. The internal state is
still correct, so there is no error state and no failure.

4.Test case that results in an error state but not a failure.
Attendance record: [0, 0, 1, 1, 1, 1, 1, 1, 1, 1]
True number of absences = 2 (indices 0 and 1).
Expected output: false (the student should pass).
Actual output: false.
 The program skips index 0, so it only counts one absence. The
internal absent_count is incorrect (error state), but since absent_count < 3,
the returned value is still false, which matches the expected result. So there
is an error state but no failure.

5.Test case that results in failure.
Attendance record: [0, 0, 0, 1, 1, 1, 1, 1, 1, 1]
True number of absences = 3 (indices 0, 1, and 2).
Expected output: true (the student should fail).
Actual output: false.
 The program ignores the absence at index 0 and only counts
absences at indices 1 and 2, so its absent_count is 2. Because 2 < 3, it
returns false. This is a failure because the observed output does not match
the expected result.
*/

//Buggy function from the lab
//A student fails the lecture if they have 3 or more absences (0 = absent, 1 = present).
//This function is intentionally buggy (starts loop at index 1).
bool fail_lecture(const std::vector<int>& attendance_records) {
    int absent_count = 0;
    for (int i = 1; i < static_cast<int>(attendance_records.size()); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

//Corrected version
bool fail_lecture_fixed(const std::vector<int>& attendance_records) {
    int absent_count = 0;
    //start from index 0 so we count all lectures
    for (int i = 0; i < static_cast<int>(attendance_records.size()); ++i) {
        absent_count += (attendance_records[i] == 0);
    }
    return absent_count >= 3;
}

//Helper to run a single test case
void run_test(const std::string &name,
              const std::vector<int>& records,
              bool expected) {
    bool actual = fail_lecture(records);  //call the BUGGY version

    std::cout << name << ":\n  attendance: ";
    for (int v : records) {
        std::cout << v << " ";
    }
    std::cout << "\n  expected fail? " << (expected ? "true" : "false")
              << "\n  actual fail?   " << (actual ? "true" : "false")
              << "\n\n";
}

int main() {
    std::cout << "Lab 13: Debugging and Testing\n\n";

    //Q3: executes fault, no error state
    //Attendance: [1, 0, 0, 1, 1, 1, 1, 1, 1, 1]
    std::vector<int> q3 = {1, 0, 0, 1, 1, 1, 1, 1, 1, 1};
    bool expected_q3 = false; // 2 absences -> pass

    //Q4: error state but no failure
    //Attendance: [0, 0, 1, 1, 1, 1, 1, 1, 1, 1]
    std::vector<int> q4 = {0, 0, 1, 1, 1, 1, 1, 1, 1, 1};
    bool expected_q4 = false; // 2 absences -> pass

    //Q5: failure
    //Attendance: [0, 0, 0, 1, 1, 1, 1, 1, 1, 1]
    std::vector<int> q5 = {0, 0, 0, 1, 1, 1, 1, 1, 1, 1};
    bool expected_q5 = true;  //3 absences -> should fail

    run_test("Q3 test", q3, expected_q3);
    run_test("Q4 test", q4, expected_q4);
    run_test("Q5 test", q5, expected_q5);

    std::cout << "Note: fail_lecture_fixed() shows the corrected loop starting at index 0.\n";

    return 0;
}
