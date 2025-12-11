#include "DJControllerService.h"
#include "MP3Track.h"
#include "WAVTrack.h"
#include <iostream>
#include <memory>

DJControllerService::DJControllerService(size_t cache_size)
    : cache(cache_size) {}
/**
 * TODO: Implement loadTrackToCache method
 */
int DJControllerService::loadTrackToCache(AudioTrack& track) {
    if (cache.contains(track.get_title())) {
        cache.get(track.get_title());
        return 1;
    }

    PointerWrapper<AudioTrack> track_clone = track.clone();

    if (!track_clone.get()) {
        std::cout << "[ERROR] Track \"" <<track.get_title()<< "\" failed to clone track.\n";
        return 0;
    }

    track_clone->load();
    track_clone->analyze_beatgrid();

    bool evicted = cache.put(std::move(track_clone));

    if (evicted) {
        return -1;
    }
    return 0; 
}

void DJControllerService::set_cache_size(size_t new_size) {
    cache.set_capacity(new_size);
}

void DJControllerService::displayCacheStatus() const {
    std::cout << "\n=== Cache Status ===\n";
    cache.displayStatus();
    std::cout << "====================\n";
}

/**
 * TODO: Implement getTrackFromCache method
 */
AudioTrack* DJControllerService::getTrackFromCache(const std::string& track_title) {
    return cache.get(track_title);
}
