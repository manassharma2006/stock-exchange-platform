#include "Complaint.h"

int Complaint::complaintCount = 0;

Complaint::Complaint(int id, const std::string& type, const std::string& date)
    : complaintID(id), type(type), status("OPEN"), dateFiled(date) {
    complaintCount++;
    std::cout << "[Complaint] Filed #" << id << " [" << type << "]\n";
}

Complaint::~Complaint() {
    complaintCount--;
    std::cout << "[Complaint] Closed complaint #" << complaintID << "\n";
}

void Complaint::updateStatus(const std::string& newStatus) {
    status = newStatus;
    std::cout << "[Complaint] #" << complaintID << " status -> " << newStatus << "\n";
}

void Complaint::addRemarks(const std::string& remark) {
    remarks += remark + "; ";
    std::cout << "[Complaint] Remark added: " << remark << "\n";
}

void Complaint::displayInfo() const {
    std::cout << "  Complaint #" << complaintID
              << " | Type: " << type
              << " | Status: " << status
              << " | Filed: " << dateFiled << "\n";
    if (!remarks.empty())
        std::cout << "  Remarks: " << remarks << "\n";
}
