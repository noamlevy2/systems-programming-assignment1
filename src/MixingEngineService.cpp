#include "MixingEngineService.h"
#include <iostream>
#include <memory>


/**
 * TODO: Implement MixingEngineService constructor
 */
MixingEngineService::MixingEngineService()
    : decks(), active_deck(1), auto_sync(false), bpm_tolerance(0)
{
    decks[0]=nullptr;
    decks[1]=nullptr;
    std::cout<< "[MixingEngineService] Initialized with 2 empty decks.\n";
}

/**
 * TODO: Implement MixingEngineService destructor
 */
MixingEngineService::~MixingEngineService() {
    std::cout<<"[MixingEngineService] Cleaning up decks...\n";
    for(int i=0; i<2;i++) {
        if (decks[i]!=nullptr) {
            delete decks[i];
            decks[i]=nullptr;
        }
    }
}


/**
 * TODO: Implement loadTrackToDeck method
 * @param track: Reference to the track to be loaded
 * @return: Index of the deck where track was loaded, or -1 on failure
 */
int MixingEngineService::loadTrackToDeck(const AudioTrack& track) {
    std::cout<<"\n=== Loading Track to Deck ===\n";
    PointerWrapper<AudioTrack> track_clone(track.clone());
    if (!track_clone){
        std::cout<<"[ERROR] Track: \"" <<track.get_title()<< "\" failed to clone";
        return -1;
    }
    int target_deck_index = 1 - active_deck;
    std::cout<<"[Deck Switch] Target deck: " <<target_deck_index<< "\n";
    if (decks[target_deck_index]!=nullptr) {
        delete decks[target_deck_index];
        decks[target_deck_index]=nullptr;
    }
    track_clone->load();
    track_clone->analyze_beatgrid();

    if (auto_sync && decks[active_deck]!=nullptr) {
        int currentTrack_bpm = decks[active_deck]->get_bpm();  
        int newTrack_bpm = track_clone->get_bpm();        
        int diff = currentTrack_bpm- newTrack_bpm;
        if (diff<0){
            diff= (-1)*diff;
        }
        if (diff > bpm_tolerance) {
            int synced_bpm = (currentTrack_bpm + newTrack_bpm) / 2;
            track_clone->set_bpm(synced_bpm);
        }
    }
    if (auto_sync && decks[active_deck] == nullptr)
    {
        std::cout << "[Sync BPM] Cannot sync - one of the decks is empty." << std::endl;
    }


    AudioTrack* track_ptr = track_clone.release();
    decks[target_deck_index]=track_ptr;
    std::cout<<"[Load Complete] \"" <<track.get_title()<< "\" is now loaded on deck " <<target_deck_index<< "\n";
    /*if (decks[active_deck]!=nullptr) {
        std::cout<<"[Unload] Unloading previous deck " <<active_deck<< "(" <<decks[active_deck]->get_title()<< ").\n";
        delete decks[active_deck];
        decks[active_deck]=nullptr;
    }*/
    active_deck=target_deck_index;
    std::cout<<"[Active Deck] Switched to deck" <<active_deck<< "\n";
    return active_deck;
}


/**
 * @brief Display current deck status
 */
void MixingEngineService::displayDeckStatus() const {
    std::cout << "\n=== Deck Status ===\n";
    for (size_t i = 0; i < 2; ++i) {
        if (decks[i])
            std::cout << "Deck " << i << ": " << decks[i]->get_title() << "\n";
        else
            std::cout << "Deck " << i << ": [EMPTY]\n";
    }
    std::cout << "Active Deck: " << active_deck << "\n";
    std::cout << "===================\n";
}

/**
 * TODO: Implement can_mix_tracks method
 * 
 * Check if two tracks can be mixed based on BPM difference.
 * 
 * @param track: Track to check for mixing compatibility
 * @return: true if BPM difference <= tolerance, false otherwise
 */
bool MixingEngineService::can_mix_tracks(const PointerWrapper<AudioTrack>& track) const {
    if (decks[active_deck]==nullptr){
        return false;
    }
    if (!track) {
        return false;
    }
    int newBPM = track->get_bpm();
    int currBPM = decks[active_deck]->get_bpm();
    int diff = newBPM-currBPM;
    if (diff<0){
        diff=(-1)*diff;
    }
    return diff<=bpm_tolerance;
    
}

/**
 * TODO: Implement sync_bpm method
 * @param track: Track to synchronize with active deck
 */
void MixingEngineService::sync_bpm(const PointerWrapper<AudioTrack>& track) const {
    if (track && decks[active_deck]!=nullptr){
        int originalBPM = track->get_bpm();
        int currBPM = decks[active_deck]->get_bpm();
        int avgBPM = (originalBPM+currBPM)/2;
        track->set_bpm(avgBPM);
        std::cout<<"[Sync BPM] Syncing BPM from "  <<originalBPM<< " to " <<avgBPM<< " .\n";
    }

}
