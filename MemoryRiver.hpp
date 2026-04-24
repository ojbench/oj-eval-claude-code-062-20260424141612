#ifndef BPT_MEMORYRIVER_HPP
#define BPT_MEMORYRIVER_HPP

#include <fstream>
#include <string>

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;

template<class T, int info_len = 2>
class MemoryRiver {
private:
    fstream file;
    string file_name;
    int sizeofT = sizeof(T);

    // Helper method to open file for reading and writing
    void open_file() {
        file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
    }

    // Helper method to close file
    void close_file() {
        if (file.is_open()) {
            file.close();
        }
    }

public:
    MemoryRiver() = default;

    MemoryRiver(const string& file_name) : file_name(file_name) {}

    void initialise(string FN = "") {
        if (FN != "") file_name = FN;
        file.open(file_name, std::ios::out | std::ios::binary);
        int tmp = 0;
        for (int i = 0; i < info_len; ++i)
            file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        file.close();
    }

    // Read the value of the nth int into tmp, 1-based
    void get_info(int &tmp, int n) {
        if (n > info_len || n <= 0) return;
        open_file();
        // Seek to the position of the nth int (after info header)
        file.seekg((n - 1) * sizeof(int));
        file.read(reinterpret_cast<char *>(&tmp), sizeof(int));
        close_file();
    }

    // Write tmp to the nth int position, 1-based
    void write_info(int tmp, int n) {
        if (n > info_len || n <= 0) return;
        open_file();
        // Seek to the position of the nth int (after info header)
        file.seekp((n - 1) * sizeof(int));
        file.write(reinterpret_cast<char *>(&tmp), sizeof(int));
        close_file();
    }

    // Write object t at an appropriate position in the file and return the index
    // The index is the starting position of the object
    int write(T &t) {
        open_file();

        // Seek to the end of the file
        file.seekp(0, std::ios::end);

        // Get the current position (this will be our index)
        int index = file.tellp();

        // Write the object
        file.write(reinterpret_cast<char *>(&t), sizeof(T));

        close_file();

        return index;
    }

    // Update the object at index with the value of t
    // The index is guaranteed to be from a previous write call
    void update(T &t, const int index) {
        open_file();

        // Seek to the index position
        file.seekp(index);

        // Write the updated object
        file.write(reinterpret_cast<char *>(&t), sizeof(T));

        close_file();
    }

    // Read the object at index and assign its value to t
    // The index is guaranteed to be from a previous write call
    void read(T &t, const int index) {
        open_file();

        // Seek to the index position
        file.seekg(index);

        // Read the object
        file.read(reinterpret_cast<char *>(&t), sizeof(T));

        close_file();
    }

    // Delete the object at index (no space reclamation needed)
    // The index is guaranteed to be from a previous write call
    void Delete(int index) {
        // Since no space reclamation is needed, we don't need to do anything
        // The space will just be unused
        // We could potentially mark it as deleted in the info section if needed
        // but the problem doesn't require space reclamation
    }
};


#endif //BPT_MEMORYRIVER_HPP