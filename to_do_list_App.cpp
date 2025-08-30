#include <iostream>
#include <string>
#include <ctime>
#include <sstream>


class Task {
    private:
        int id;
        std::string description;
        bool completed;
        std::string priority; // Düşük, Orta, Yüksek
        std::string createdDate;

    public:
        // Constructor
        Task(int taskId, const std::string& desc, const std::string& prio = "Orta")
            : id(taskId), description(desc), completed(false), priority(prio) {
             // Oluşturulma tarihini otomatik ayarla
             time_t now = time(0);
             char* dt = ctime(&now);
             createdDate = std::string(dt);
             createdDate.pop_back();   // Satır sonu karakterleri kaldırır
            }
            // Getter metodları
            int getId() const { return id; }
            std::string getDescription() const { return description; }
            bool isCompleted() const { return completed; }
            std::string getPriority() const { return priority; }
            std::string getCreatedDate() const { return createdDate; }
            // Setter metodları
            void setDescription(const std::string& desc) { description = desc; }
            void setCompleted(bool status) { completed = status; }
            void setPriority (const std::string& prio) { priority = prio; }

            // Görevi tamamla/tamamlanmadı olarak işaretle
            void toggleCompleted() { completed != completed; }

            // Görevi string formatında döndür (dosyaya yazma için)
            std::string toString() const {
                std::stringstream ss;
                ss << id << "|" << description << "|" << completed << "|"
                << priority << "|" << createdDate;
                return ss.str();
            }
 


};