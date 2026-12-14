//
// Created by Ali Hamdy on 13/12/2026.
//

#include "DockerManager.h"

void DockerManager::BuildContainer()
{
    json result;
    json config = {
        {"Image", "bebot-companion-robot"},
        {"HostConfig", {
            {"NetworkMode", "bridge"}
        }}
    };

    DeleteContainer();

    std::string response = Request(
        "POST",
        "/v1.51/containers/create?name=bebot-test",
        config.dump()
    );


    if (response.empty()) {
        std::cerr << "Error: Empty response from Docker daemon." << std::endl;
        return;
    }

    try {
        result = json::parse(response);
    } catch (const json::parse_error& e) {
        std::cerr << "JSON Parse Error: " << e.what() << "\nRaw response: " << response << std::endl;
    }

    containerID = result["Id"];

}

void DockerManager::StartContainer()
{
    Request("POST","/v1.51/containers/" + containerID + "/start" , "");
}

void DockerManager::StopContainer()
{
    Request("POST","/v1.51/containers/" + containerID + "/kill" , "");


}

void DockerManager::DeleteContainer()
{
    Request("DELETE", "/v1.51/containers/bebot-test?force=true", "");

}

void DockerManager::GetStats()
{
    auto Now = std::chrono::steady_clock::now();
    if (Now - LastStatsUpdate >= StatsInterval) {
        LastStatsUpdate = Now;
        json result;
        std::string response = Request("GET","/v1.51/containers/" + containerID + "/stats" , "");

        try {
            result = json::parse(response);
        } catch (const json::parse_error& e) {
        }
        std::cout<<result<<std::endl;

    }


}

std::string DockerManager::Request(const std::string &method, const std::string &endpoint, const std::string &body)
{
    CURL* curl = curl_easy_init();

    if (!curl)
        throw std::runtime_error("Failed to create CURL handle");

    std::string response;

    std::string url = "http://localhost" + endpoint;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

    curl_easy_setopt(
        curl,
        CURLOPT_UNIX_SOCKET_PATH,
        SocketPath.c_str()
    );

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, method.c_str());

    struct curl_slist* headers = nullptr;

    headers = curl_slist_append(
        headers,
        "Content-Type: application/json"
    );

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

    if (!body.empty()) {
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());

        curl_easy_setopt(
            curl,
            CURLOPT_POSTFIELDSIZE,
            static_cast<long>(body.size())
        );
    }

    CURLcode res = curl_easy_perform(curl);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) {
        throw std::runtime_error(std::string("Curl error: ") + curl_easy_strerror(res));
    }
    return response;

}

size_t DockerManager::WriteCallback(char *contents, size_t size, size_t nmemb, void *userData)
{
    size_t totalSize = size * nmemb;

    auto* response = static_cast<std::string*>(userData);
    response->append(contents , totalSize);

    return totalSize;
}

void DockerManager::PerformAction(actions action)
{
    switch (action) {

        case Build:
            BuildContainer();
            break;
        case Start:
            StartContainer();
            break;
        case Stop:
            StopContainer();
            break;
        case Delete:
            DeleteContainer();
            break;
        case stats:
            GetStats();
            break;
    }
}

DockerManager::DockerManager()
{
}

DockerManager::~DockerManager()
{
    Request("DELETE", "/v1.51/containers/bebot-test?force=true", "");

}
