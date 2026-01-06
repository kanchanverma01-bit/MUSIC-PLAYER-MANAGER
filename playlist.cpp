#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// ---------------- NODE STRUCT ----------------
struct Song {
    int id;
    string name;
    string artist;
    int duration;
    Song* prev;
    Song* next;
};

// ---------------- PLAYLIST CLASS ----------------
class Playlist {
private:
    Song* head;
    Song* tail;
    Song* current;
    int nextId;

public:
    Playlist() {
        head = NULL;
        tail = NULL;
        current = NULL;
        nextId = 1;
    }

    // Add song at end
    void addSong(string name, string artist, int duration) {
        Song* newSong = new Song();
        newSong->id = nextId++;
        newSong->name = name;
        newSong->artist = artist;
        newSong->duration = duration;
        newSong->prev = NULL;
        newSong->next = NULL;

        if (head == NULL) {
            head = tail = current = newSong;
        } else {
            tail->next = newSong;
            newSong->prev = tail;
            tail = newSong;
        }

        cout << "Song added successfully (ID: " << newSong->id << ").\n";
    }

    // Delete song by ID
    void deleteSong(int id) {
        if (head == NULL) {
            cout << "Playlist is empty!\n";
            return;
        }

        Song* temp = head;
        while (temp != NULL && temp->id != id) {
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Song with ID " << id << " not found.\n";
            return;
        }

        if (temp == head) head = temp->next;
        if (temp == tail) tail = temp->prev;
        if (temp->prev != NULL) temp->prev->next = temp->next;
        if (temp->next != NULL) temp->next->prev = temp->prev;

        if (current == temp) {
            if (temp->next != NULL) current = temp->next;
            else current = temp->prev;
        }

        delete temp;
        cout << "Song deleted successfully.\n";
    }

    // Search by name
    void searchSong(string key) {
        if (head == NULL) {
            cout << "Playlist is empty.\n";
            return;
        }

        Song* temp = head;
        bool found = false;

        while (temp != NULL) {
            if (temp->name.find(key) != string::npos ||
                temp->artist.find(key) != string::npos) {
                cout << "\nFound Song:\n";
                cout << "ID: " << temp->id << "\n";
                cout << "Name: " << temp->name << "\n";
                cout << "Artist: " << temp->artist << "\n";
                cout << "Duration: " << temp->duration << " sec\n";
                found = true;
            }
            temp = temp->next;
        }

        if (!found)
            cout << "No song matched your search.\n";
    }

    // Display playlist
    void displayPlaylist() {
        if (head == NULL) {
            cout << "Playlist is empty.\n";
            return;
        }

        Song* temp = head;
        cout << "\n--- PLAYLIST ---\n";

        while (temp != NULL) {
            cout << "ID: " << temp->id
                 << " | Name: " << temp->name
                 << " | Artist: " << temp->artist
                 << " | Duration: " << temp->duration;

            if (temp == current)
                cout << "  <-- Playing";

            cout << "\n";

            temp = temp->next;
        }
    }

    // Play Next Song
    void playNext() {
        if (current == NULL) {
            cout << "Playlist empty.\n";
            return;
        }
        if (current->next == NULL) {
            cout << "Already at last song!\n";
        } else {
            current = current->next;
            cout << "Now playing: " << current->name << "\n";
        }
    }

    // Play Previous Song
    void playPrevious() {
        if (current == NULL) {
            cout << "Playlist empty.\n";
            return;
        }
        if (current->prev == NULL) {
            cout << "Already at first song!\n";
        } else {
            current = current->prev;
            cout << "Now playing: " << current->name << "\n";
        }
    }

    // Reverse Playlist (Linked List Reverse)
    void reversePlaylist() {
        if (head == NULL || head->next == NULL) {
            cout << "Not enough songs to reverse.\n";
            return;
        }

        Song* temp = NULL;
        Song* currentNode = head;

        while (currentNode != NULL) {
            temp = currentNode->prev;
            currentNode->prev = currentNode->next;
            currentNode->next = temp;
            currentNode = currentNode->prev;
        }

        if (temp != NULL)
            head = temp->prev;

        cout << "Playlist reversed successfully.\n";
        current = head;
    }

    // Shuffle Playlist (swap values, NOT pointers)
    void shufflePlaylist() {
        if (head == NULL || head->next == NULL) {
            cout << "Not enough songs to shuffle.\n";
            return;
        }

        Song* temp1 = head;
        int count = 0;

        while (temp1 != NULL) {
            count++;
            temp1 = temp1->next;
        }

        Song* arr[count];
        temp1 = head;
        int i = 0;

        while (temp1 != NULL) {
            arr[i++] = temp1;
            temp1 = temp1->next;
        }

        for (int j = 0; j < count; j++) {
            int r = rand() % count;

            swap(arr[j]->id, arr[r]->id);
            swap(arr[j]->name, arr[r]->name);
            swap(arr[j]->artist, arr[r]->artist);
            swap(arr[j]->duration, arr[r]->duration);
        }

        cout << "Playlist shuffled successfully.\n";
        current = head;
    }

    // Sort by Name (Bubble sort)
    void sortPlaylist() {
        if (head == NULL) {
            cout << "Playlist empty.\n";
            return;
        }

        bool swapped;
        Song* ptr1;
        Song* lptr = NULL;

        do {
            swapped = false;
            ptr1 = head;

            while (ptr1->next != lptr) {
                if (ptr1->name > ptr1->next->name) {
                    swap(ptr1->id, ptr1->next->id);
                    swap(ptr1->name, ptr1->next->name);
                    swap(ptr1->artist, ptr1->next->artist);
                    swap(ptr1->duration, ptr1->next->duration);
                    swapped = true;
                }
                ptr1 = ptr1->next;
            }
            lptr = ptr1;

        } while (swapped);

        cout << "Playlist sorted alphabetically.\n";
        current = head;
    }
};

// ---------------- MAIN MENU ----------------
int main() {
    Playlist p;
    int choice;

    while (true) {
        cout << "\n===== MUSIC PLAYLIST MANAGER =====\n";
        cout << "1. Add Song\n";
        cout << "2. Delete Song\n";
        cout << "3. Search Song\n";
        cout << "4. Display Playlist\n";
        cout << "5. Play Next\n";
        cout << "6. Play Previous\n";
        cout << "7. Shuffle Playlist\n";
        cout << "8. Sort Playlist\n";
        cout << "9. Reverse Playlist\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        cin.ignore(); // clear leftover newline

        if (choice == 1) {
            string name, artist;
            int duration;
            cout << "Enter song name: ";
            getline(cin, name);
            cout << "Enter artist name: ";
            getline(cin, artist);
            cout << "Enter duration (seconds): ";
            cin >> duration;

            p.addSong(name, artist, duration);
        }

        else if (choice == 2) {
            int id;
            cout << "Enter Song ID to delete: ";
            cin >> id;
            p.deleteSong(id);
        }

        else if (choice == 3) {
            string key;
            cout << "Enter text to search: ";
            cin.ignore();
            getline(cin, key);
            p.searchSong(key);
        }

        else if (choice == 4) {
            p.displayPlaylist();
        }

        else if (choice == 5) {
            p.playNext();
        }

        else if (choice == 6) {
            p.playPrevious();
        }

        else if (choice == 7) {
            p.shufflePlaylist();
        }

        else if (choice == 8) {
            p.sortPlaylist();
        }

        else if (choice == 9) {
            p.reversePlaylist();
        }

        else if (choice == 0) {
            cout << "Exiting program...\n";
            break;
        }

        else {
            cout << "Invalid choice! Try to choose from above options.\n";
        }
    }

    return 0;
}