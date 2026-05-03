#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <ctime>
#include <cstdlib>

using namespace std;


struct Song {
    string title;
    string artist;
    string genre;
    int duration; 
    
    Song(string t, string a, string g, int d) {
        title = t;
        artist = a;
        genre = g;
        duration = d;
    }
    
    void display() {
        int minutes = duration / 60;
        int seconds = duration % 60;
        cout << "Title: " << title << endl;
        cout << "Artist: " << artist << endl;
        cout << "Genre: " << genre << endl;
        cout << "Duration: " << minutes << ":" << (seconds < 10 ? "0" : "") << seconds << endl;
    }
};


struct AVLNode {
    Song* song;
    AVLNode* left;
    AVLNode* right;
    int height;
    
    AVLNode(Song* s) {
        song = s;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};


class AVLTree {
private:
    AVLNode* root;
    
    
    int getHeight(AVLNode* node) {
        if (node == nullptr) return 0;
        return node->height;
    }
    
    
    int getBalance(AVLNode* node) {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }
    
    
    void updateHeight(AVLNode* node) {
        if (node != nullptr) {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
        }
    }
    
    
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T = x->right;
        
        x->right = y;
        y->left = T;
        
        updateHeight(y);
        updateHeight(x);
        
        return x;
    }
    
    
    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T = y->left;
        
        y->left = x;
        x->right = T;
        
        updateHeight(x);
        updateHeight(y);
        
        return y;
    }
    
    
    AVLNode* insertNode(AVLNode* node, Song* song) {
        
        if (node == nullptr) {
            return new AVLNode(song);
        }
        
        if (song->title < node->song->title) {
            node->left = insertNode(node->left, song);
        } else if (song->title > node->song->title) {
            node->right = insertNode(node->right, song);
        } else {
            return node;
        }
        
        
        updateHeight(node);
        
        
        int balance = getBalance(node);
        
        
        if (balance > 1 && song->title < node->left->song->title) {
            return rightRotate(node);
        }
        
        
        if (balance < -1 && song->title > node->right->song->title) {
            return leftRotate(node);
        }
        
        
        if (balance > 1 && song->title > node->left->song->title) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        
        
        if (balance < -1 && song->title < node->right->song->title) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        
        return node;
    }
    
    
    AVLNode* findMin(AVLNode* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }
    
    
    AVLNode* deleteNode(AVLNode* node, string title) {
        if (node == nullptr) return node;
        
        if (title < node->song->title) {
            node->left = deleteNode(node->left, title);
        } else if (title > node->song->title) {
            node->right = deleteNode(node->right, title);
        } else {
            // Node to be deleted found
            if (node->left == nullptr || node->right == nullptr) {
                AVLNode* temp = node->left ? node->left : node->right;
                
                if (temp == nullptr) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                
                delete temp;
            } else {
                AVLNode* temp = findMin(node->right);
                node->song = temp->song;
                node->right = deleteNode(node->right, temp->song->title);
            }
        }
        
        if (node == nullptr) return node;
        
        
        updateHeight(node);
        int balance = getBalance(node);
        
        
        if (balance > 1 && getBalance(node->left) >= 0) {
            return rightRotate(node);
        }
        
        
        if (balance > 1 && getBalance(node->left) < 0) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        
        
        if (balance < -1 && getBalance(node->right) <= 0) {
            return leftRotate(node);
        }
        
        
        if (balance < -1 && getBalance(node->right) > 0) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        
        return node;
    }
    
    
    AVLNode* searchNode(AVLNode* node, string title) {
        if (node == nullptr) return nullptr;
        
        string lowerTitle = title;
        string lowerNodeTitle = node->song->title;
        transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
        transform(lowerNodeTitle.begin(), lowerNodeTitle.end(), lowerNodeTitle.begin(), ::tolower);
        
        if (lowerTitle == lowerNodeTitle) {
            return node;
        } else if (title < node->song->title) {
            return searchNode(node->left, title);
        } else {
            return searchNode(node->right, title);
        }
    }
    
    
    void inorderTraversal(AVLNode* node) {
        if (node != nullptr) {
            inorderTraversal(node->left);
            cout << "\n--- Song ---" << endl;
            node->song->display();
            inorderTraversal(node->right);
        }
    }
    
    
    void searchPartial(AVLNode* node, string keyword, vector<Song*>& results) {
        if (node == nullptr) return;
        
        searchPartial(node->left, keyword, results);
        
        string lowerTitle = node->song->title;
        string lowerKeyword = keyword;
        transform(lowerTitle.begin(), lowerTitle.end(), lowerTitle.begin(), ::tolower);
        transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(), ::tolower);
        
        if (lowerTitle.find(lowerKeyword) != string::npos) {
            results.push_back(node->song);
        }
        
        searchPartial(node->right, keyword, results);
    }
    

    void searchByArtist(AVLNode* node, string artist, vector<Song*>& results) {
        if (node == nullptr) return;
        
        searchByArtist(node->left, artist, results);
        
        string lowerArtist = node->song->artist;
        string lowerSearch = artist;
        transform(lowerArtist.begin(), lowerArtist.end(), lowerArtist.begin(), ::tolower);
        transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
        
        if (lowerArtist.find(lowerSearch) != string::npos) {
            results.push_back(node->song);
        }
        
        searchByArtist(node->right, artist, results);
    }
    
    
    void searchByGenre(AVLNode* node, string genre, vector<Song*>& results) {
        if (node == nullptr) return;
        
        searchByGenre(node->left, genre, results);
        
        string lowerGenre = node->song->genre;
        string lowerSearch = genre;
        transform(lowerGenre.begin(), lowerGenre.end(), lowerGenre.begin(), ::tolower);
        transform(lowerSearch.begin(), lowerSearch.end(), lowerSearch.begin(), ::tolower);
        
        if (lowerGenre.find(lowerSearch) != string::npos) {
            results.push_back(node->song);
        }
        
        searchByGenre(node->right, genre, results);
    }
    
public:
    AVLTree() {
        root = nullptr;
    }
    
    void insert(Song* song) {
        root = insertNode(root, song);
    }
    
    void remove(string title) {
        root = deleteNode(root, title);
    }
    
    Song* search(string title) {
        AVLNode* result = searchNode(root, title);
        return result ? result->song : nullptr;
    }
    
    void displayAll() {
        if (root == nullptr) {
            cout << "Playlist is empty!" << endl;
            return;
        }
        cout << "\n========== ALL SONGS (Sorted by Title) ==========" << endl;
        inorderTraversal(root);
        cout << "\n=================================================" << endl;
    }
    
    vector<Song*> searchByKeyword(string keyword) {
        vector<Song*> results;
        searchPartial(root, keyword, results);
        return results;
    }
    
    vector<Song*> findByArtist(string artist) {
        vector<Song*> results;
        searchByArtist(root, artist, results);
        return results;
    }
    
    vector<Song*> findByGenre(string genre) {
        vector<Song*> results;
        searchByGenre(root, genre, results);
        return results;
    }
};


struct PlaylistNode {
    Song* song;
    PlaylistNode* next;
    PlaylistNode* prev;
    
    PlaylistNode(Song* s) {
        song = s;
        next = nullptr;
        prev = nullptr;
    }
};

class Playlist {
private:
    PlaylistNode* head;
    PlaylistNode* tail;
    PlaylistNode* current;
    string name;
    
public:
    Playlist(string n) {
        head = nullptr;
        tail = nullptr;
        current = nullptr;
        name = n;
    }
    
    void addSong(Song* song) {
        PlaylistNode* newNode = new PlaylistNode(song);
        
        if (head == nullptr) {
            head = tail = current = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        
        cout << "Song added to playlist: " << song->title << endl;
    }
    
    void removeSong(string title) {
        PlaylistNode* temp = head;
        
        while (temp != nullptr) {
            if (temp->song->title == title) {
                if (temp == head) {
                    head = head->next;
                    if (head != nullptr) head->prev = nullptr;
                } else if (temp == tail) {
                    tail = tail->prev;
                    if (tail != nullptr) tail->next = nullptr;
                } else {
                    temp->prev->next = temp->next;
                    temp->next->prev = temp->prev;
                }
                
                if (current == temp) {
                    current = temp->next ? temp->next : head;
                }
                
                delete temp;
                cout << "Song removed from playlist!" << endl;
                return;
            }
            temp = temp->next;
        }
        
        cout << "Song not found in playlist!" << endl;
    }
    
    void displayPlaylist() {
        if (head == nullptr) {
            cout << "Playlist is empty!" << endl;
            return;
        }
        
        cout << "\n===== Playlist: " << name << " =====" << endl;
        PlaylistNode* temp = head;
        int count = 1;
        
        while (temp != nullptr) {
            cout << "\n" << count++ << ". ";
            if (temp == current) cout << "[NOW PLAYING] ";
            temp->song->display();
            temp = temp->next;
        }
        cout << "\n================================" << endl;
    }
    
    void play() {
        if (current != nullptr) {
            cout << "\nNow playing: " << current->song->title << " by " << current->song->artist << endl;
        } else {
            cout << "No song to play!" << endl;
        }
    }
    
    void next() {
        if (current != nullptr && current->next != nullptr) {
            current = current->next;
            cout << "\nSkipped to next song!" << endl;
            play();
        } else {
            cout << "No next song!" << endl;
        }
    }
    
    void previous() {
        if (current != nullptr && current->prev != nullptr) {
            current = current->prev;
            cout << "\nGoing back to previous song!" << endl;
            play();
        } else {
            cout << "No previous song!" << endl;
        }
    }
    
    void shuffle() {
        if (head == nullptr) {
            cout << "Playlist is empty!" << endl;
            return;
        }
        
        vector<Song*> songs;
        PlaylistNode* temp = head;
        
        while (temp != nullptr) {
            songs.push_back(temp->song);
            temp = temp->next;
        }
        
        while (head != nullptr) {
            PlaylistNode* toDelete = head;
            head = head->next;
            delete toDelete;
        }
        
        head = tail = current = nullptr;
        
        srand(time(0));
        random_shuffle(songs.begin(), songs.end());
        
        
        for (Song* s : songs) {
            addSong(s);
        }
        
        cout << "Playlist shuffled!" << endl;
    }
};


class MusicOrganizer {
private:
    AVLTree library;
    vector<Song*> allSongs;
    vector<Playlist*> playlists;
    
public:
    ~MusicOrganizer() {
        for (Song* s : allSongs) delete s;
        for (Playlist* p : playlists) delete p;
    }
    
    void addSongToLibrary() {
        string title, artist, genre;
        int duration;
        
        cout << "\nEnter song title: ";
        cin.ignore();
        getline(cin, title);
        
        cout << "Enter artist name: ";
        getline(cin, artist);
        
        cout << "Enter genre: ";
        getline(cin, genre);
        
        cout << "Enter duration (in seconds): ";
        cin >> duration;
        
        Song* newSong = new Song(title, artist, genre, duration);
        allSongs.push_back(newSong);
        library.insert(newSong);
        
        cout << "\nSong added to library successfully!" << endl;
    }
    
    void removeSongFromLibrary() {
        string title;
        cout << "\nEnter song title to remove: ";
        cin.ignore();
        getline(cin, title);
        
        library.remove(title);
        cout << "Song removed from library!" << endl;
    }
    
    void searchSong() {
        int choice;
        cout << "\n--- Search Options ---" << endl;
        cout << "1. Search by exact title" << endl;
        cout << "2. Search by keyword" << endl;
        cout << "3. Search by artist" << endl;
        cout << "4. Search by genre" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        if (choice == 1) {
            string title;
            cout << "Enter song title: ";
            cin.ignore();
            getline(cin, title);
            
            Song* result = library.search(title);
            if (result != nullptr) {
                cout << "\n--- Song Found ---" << endl;
                result->display();
            } else {
                cout << "Song not found!" << endl;
            }
        } else if (choice == 2) {
            string keyword;
            cout << "Enter keyword: ";
            cin.ignore();
            getline(cin, keyword);
            
            vector<Song*> results = library.searchByKeyword(keyword);
            displayResults(results);
        } else if (choice == 3) {
            string artist;
            cout << "Enter artist name: ";
            cin.ignore();
            getline(cin, artist);
            
            vector<Song*> results = library.findByArtist(artist);
            displayResults(results);
        } else if (choice == 4) {
            string genre;
            cout << "Enter genre: ";
            cin.ignore();
            getline(cin, genre);
            
            vector<Song*> results = library.findByGenre(genre);
            displayResults(results);
        }
    }
    
    void displayResults(vector<Song*>& results) {
        if (results.empty()) {
            cout << "No songs found!" << endl;
            return;
        }
        
        cout << "\n--- Search Results (" << results.size() << " songs) ---" << endl;
        for (int i = 0; i < results.size(); i++) {
            cout << "\n" << (i + 1) << ". ";
            results[i]->display();
        }
    }
    
    void createPlaylist() {
        string name;
        cout << "\nEnter playlist name: ";
        cin.ignore();
        getline(cin, name);
        
        Playlist* newPlaylist = new Playlist(name);
        playlists.push_back(newPlaylist);
        
        cout << "Playlist created successfully!" << endl;
    }
    
    void addSongToPlaylist() {
        if (playlists.empty()) {
            cout << "No playlists available! Create one first." << endl;
            return;
        }
        
        cout << "\n--- Available Playlists ---" << endl;
        for (int i = 0; i < playlists.size(); i++) {
            cout << (i + 1) << ". Playlist " << (i + 1) << endl;
        }
        
        int playlistChoice;
        cout << "Select playlist: ";
        cin >> playlistChoice;
        
        if (playlistChoice < 1 || playlistChoice > playlists.size()) {
            cout << "Invalid choice!" << endl;
            return;
        }
        
        string title;
        cout << "Enter song title to add: ";
        cin.ignore();
        getline(cin, title);
        
        Song* song = library.search(title);
        if (song != nullptr) {
            playlists[playlistChoice - 1]->addSong(song);
        } else {
            cout << "Song not found in library!" << endl;
        }
    }
    
    void managePlaylist() {
        if (playlists.empty()) {
            cout << "No playlists available!" << endl;
            return;
        }
        
        cout << "\n--- Select Playlist ---" << endl;
        for (int i = 0; i < playlists.size(); i++) {
            cout << (i + 1) << ". Playlist " << (i + 1) << endl;
        }
        
        int choice;
        cout << "Enter choice: ";
        cin >> choice;
        
        if (choice < 1 || choice > playlists.size()) {
            cout << "Invalid choice!" << endl;
            return;
        }
        
        Playlist* selectedPlaylist = playlists[choice - 1];
        
        while (true) {
            cout << "\n--- Playlist Controls ---" << endl;
            cout << "1. Display playlist" << endl;
            cout << "2. Play current song" << endl;
            cout << "3. Next song" << endl;
            cout << "4. Previous song" << endl;
            cout << "5. Remove song" << endl;
            cout << "6. Shuffle playlist" << endl;
            cout << "7. Back to main menu" << endl;
            cout << "Enter choice: ";
            
            int playlistChoice;
            cin >> playlistChoice;
            
            if (playlistChoice == 1) {
                selectedPlaylist->displayPlaylist();
            } else if (playlistChoice == 2) {
                selectedPlaylist->play();
            } else if (playlistChoice == 3) {
                selectedPlaylist->next();
            } else if (playlistChoice == 4) {
                selectedPlaylist->previous();
            } else if (playlistChoice == 5) {
                string title;
                cout << "Enter song title to remove: ";
                cin.ignore();
                getline(cin, title);
                selectedPlaylist->removeSong(title);
            } else if (playlistChoice == 6) {
                selectedPlaylist->shuffle();
            } else if (playlistChoice == 7) {
                break;
            } else {
                cout << "Invalid choice!" << endl;
            }
        }
    }
    
    void displayLibrary() {
        library.displayAll();
    }
    
    void loadSampleData() {
        allSongs.push_back(new Song("Blinding Lights", "The Weeknd", "Pop", 200));
        allSongs.push_back(new Song("Shape of You", "Ed Sheeran", "Pop", 233));
        allSongs.push_back(new Song("Bohemian Rhapsody", "Queen", "Rock", 354));
        allSongs.push_back(new Song("Stairway to Heaven", "Led Zeppelin", "Rock", 482));
        allSongs.push_back(new Song("Humble", "Kendrick Lamar", "Hip Hop", 177));
        allSongs.push_back(new Song("God's Plan", "Drake", "Hip Hop", 198));
        allSongs.push_back(new Song("Rolling in the Deep", "Adele", "Soul", 228));
        allSongs.push_back(new Song("Someone Like You", "Adele", "Soul", 285));
        
        for (Song* song : allSongs) {
            library.insert(song);
        }
        
        cout << "Sample songs loaded into library!" << endl;
    }
    
    void run() {
        cout << "\n========================================" << endl;
        cout << "   MUSIC PLAYLIST ORGANIZER" << endl;
        cout << "========================================" << endl;
        
        loadSampleData();
        
        while (true) {
            cout << "\n--- Main Menu ---" << endl;
            cout << "1. Add song to library" << endl;
            cout << "2. Remove song from library" << endl;
            cout << "3. Search songs" << endl;
            cout << "4. Display all songs" << endl;
            cout << "5. Create new playlist" << endl;
            cout << "6. Add song to playlist" << endl;
            cout << "7. Manage playlist" << endl;
            cout << "8. Exit" << endl;
            cout << "Enter your choice: ";
            
            int choice;
            cin >> choice;
            
            switch (choice) {
                case 1:
                    addSongToLibrary();
                    break;
                case 2:
                    removeSongFromLibrary();
                    break;
                case 3:
                    searchSong();
                    break;
                case 4:
                    displayLibrary();
                    break;
                case 5:
                    createPlaylist();
                    break;
                case 6:
                    addSongToPlaylist();
                    break;
                case 7:
                    managePlaylist();
                    break;
                case 8:
                    cout << "\nThank you for using Music Playlist Organizer!" << endl;
                    return;
                default:
                    cout << "Invalid choice! Try again." << endl;
            }
        }
    }
};

int main() {
    MusicOrganizer organizer;
    organizer.run();
    return 0;
}