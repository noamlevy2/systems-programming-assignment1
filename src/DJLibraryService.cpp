#include "DJLibraryService.h"
#include "SessionFileParser.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>
#include <filesystem>
#include <algorithm>


DJLibraryService::DJLibraryService(const Playlist& playlist) 
    : playlist(playlist), library() {}

DJLibraryService::~DJLibraryService() {
    for (AudioTrack* track : library) {
        if (track!=nullptr) {
            delete track;
        }
    }
    library.clear();
}

/**
 * @brief Load a playlist from track indices referencing the library
 * @param library_tracks Vector of track info from config
 */
void DJLibraryService::buildLibrary(const std::vector<SessionConfig::TrackInfo>& library_tracks) {
    for (const auto& TrackInfo : library_tracks) {
        AudioTrack* added_track = nullptr;
        if (TrackInfo.type == "MP3") {
            added_track = new MP3Track(TrackInfo.title, TrackInfo.artists, 
            TrackInfo.duration_seconds, TrackInfo.bpm, TrackInfo.extra_param1, TrackInfo. extra_param2);
            //std::cout<<"MP3Track created: " <<TrackInfo.extra_param1<< " kbps \n";

        }
        else if (TrackInfo.type == "WAV") {
            added_track = new WAVTrack(TrackInfo.title, TrackInfo.artists, 
            TrackInfo.duration_seconds, TrackInfo.bpm, TrackInfo.extra_param1, TrackInfo. extra_param2);
            //std::cout<<"WAVTrack created: " <<TrackInfo.extra_param1<< " Hz/ " <<TrackInfo.extra_param2<< " bit \n";
        }
        library.push_back(added_track);
    }
    std::cout<<"[INFO] Track library built: " <<library_tracks.size()<< " tracks loaded \n";
}

/**
 * @brief Display the current state of the DJ library playlist
 * 
 */
void DJLibraryService::displayLibrary() const {
    std::cout << "=== DJ Library Playlist: " 
              << playlist.get_name() << " ===" << std::endl;

    if (playlist.is_empty()) {
        std::cout << "[INFO] Playlist is empty.\n";
        return;
    }

    // Let Playlist handle printing all track info
    playlist.display();

    std::cout << "Total duration: " << playlist.get_total_duration() << " seconds" << std::endl;
}

/**
 * @brief Get a reference to the current playlist
 * 
 * @return Playlist& 
 */
Playlist& DJLibraryService::getPlaylist() {
    // Your implementation here
    return playlist;
}

/**
 * TODO: Implement findTrack method
 * 
 * HINT: Leverage Playlist's find_track method
 */
AudioTrack* DJLibraryService::findTrack(const std::string& track_title) {
    for (AudioTrack* track : library) {
        if (track && track->get_title() == track_title) {
            return track;
        }
    }
    return nullptr;
}


void DJLibraryService::loadPlaylistFromIndices(const std::string& playlist_name, 
                                               const std::vector<int>& track_indices) {
    std::cout<<" [INFO] Loading playlist: " <<playlist_name<< "\n";
    playlist = Playlist (playlist_name);
    for(size_t index : track_indices) {
        if (index<1 || index>library.size()) {
            std::cout << "[WARNING] Invalid track index: " <<index<< "\n";
            continue;
        }
        AudioTrack* loaded_track = library[index-1];
        PointerWrapper<AudioTrack> cloned_track=loaded_track->clone();
        if (!cloned_track) {
            std::cout << "[ERROR] Track: \"" <<loaded_track->get_title()<< "\" failed to clone\n";
        }
        else {
            AudioTrack* clone_ptr = cloned_track.release();
            clone_ptr->load();
            clone_ptr->analyze_beatgrid();
            playlist.add_track(clone_ptr);
            //std::cout<<"Added '" <<clone_ptr->get_title()<< "' to playlist '" <<playlist_name<< "' \n";
        }
    }
    std::cout<<"[INFO] Playlist loaded: " <<playlist_name<< "(" <<playlist.get_track_count()<< " tracks). \n";
}
/**
 * TODO: Implement getTrackTitles method
 * @return Vector of track titles in the playlist
 */
std::vector<std::string> DJLibraryService::getTrackTitles() const {
    std::vector<std::string> track_titles;
    std::vector<AudioTrack*> vec_of_tracks = playlist.getTracks();

    // Reverse to restore original playlist order
    std::reverse(vec_of_tracks.begin(), vec_of_tracks.end());

    for (AudioTrack* track : vec_of_tracks) {
        if (track!=nullptr) {
            track_titles.push_back(track->get_title());
        }
    }
    return track_titles;

}


