#pragma once
#include <string>
#include <iostream>

class Complaint {
private:
    int complaintID;
    std::string type;
    std::string status;
    std::string dateFiled;
    std::string remarks;
    static int complaintCount;

public:
    Complaint(int id, const std::string& type, const std::string& date);
    ~Complaint();

    void updateStatus(const std::string& newStatus);
    void addRemarks(const std::string& remark);

    int getID() const { return complaintID; }
    std::string getStatus() const { return status; }

    static int getComplaintCount() { return complaintCount; }
    void displayInfo() const;
};
