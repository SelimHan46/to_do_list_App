#include <iostream>
#include <string>
#include <ctime>
#include <sstream>
#include <vector>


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
            
            // String'den Task oluştur (dosyadan okuma için)
            static Task fromString(const std::string& line) {
                std::stringstream ss(line);
                std::string item;
                std::vector<std::string> tokens;
                
                while (std::getline(ss, item, '|')) {
                    tokens.push_back(item);
                }

                if (tokens.size() >= 5) {
                    Task task(std::stoi(tokens[0]), tokens[1], tokens[3]);
                    task.completed = (tokens[2] == "1");
                    task.createdDate = tokens[4];
                    return task;
                }

                return Task(0, "Hatalı görev");    
            }
};

// TodoList sınıfı - Görev listesini yöneten ana sınıf 
class TodoList {
    private:
        std::vector<Task> tasks;
        int nextId;
        std::string filename;

            // Bir sonraki kullanılabilir ID'yi bul
    int getNextId() {
        int maxId = 0;
        for (const auto& task : tasks) {
            if (task.getId() > maxId) {
                maxId = task.getId();
            }
        }
        return maxId + 1;
    }
    public:
        // Constructor 
        TodoList(const std::string& file = "todo_list.txt") : filename(file) {
            loadFromFile();
            nextId = getNextId();
        }
        // Destructor - Program kapanırken otomatik kaydet
        ~TodoList() {
            saveToFile();
        }

};    