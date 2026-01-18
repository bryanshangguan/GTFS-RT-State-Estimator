#include <iostream>
#include <string>
#include <curl/curl.h>
#include "proto/gtfs-realtime.pb.h"

// helper to handle CURL data
size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
    userp->append((char*)contents, size * nmemb);
    return size * nmemb;
}

void process_feed(const std::string& binary_data) {
    transit_realtime::FeedMessage feed;
    
    if (!feed.ParseFromString(binary_data)) {
        std::cerr << "Failed to parse GTFS-RT feed." << std::endl;
        return;
    }

    std::cout << "Feed Timestamp: " << feed.header().timestamp() << std::endl;

    for (const auto& entity : feed.entity()) {
        if (entity.has_vehicle()) {
            const auto& v = entity.vehicle();
            std::cout << "Vehicle [" << v.vehicle().id() << "] "
                        << "Lat: " << v.position().latitude() 
                        << "Lon: " << v.position().longitude() << std::endl;
        }
    }
}

int main() {
    CURL* curl = curl_easy_init();
    std::string readBuffer;

    if(curl) {
        // ex: NJT or MTA RT URL
        curl_easy_setopt(curl, CURLOPT_URL, "https://api-endpoint-here/gtfs-rt");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        
        CURLcode res = curl_easy_perform(curl);
        if(res == CURLE_OK) {
            process_feed(readBuffer);
        }
        curl_easy_cleanup(curl);
    }
    return 0;
}