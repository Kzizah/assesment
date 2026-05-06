#include <bits/stdc++.h>
#include <curl/curl.h>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

size_t writeCallback(void* contents, size_t size, size_t nmemb, string* out) {
    out->append((char*)contents, size * nmemb);
    return size * nmemb;
}

string fetchURL(const string &url) {
    CURL* curl = curl_easy_init();
    string res;

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &res);
        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }

    return res;
}

vector<string> topArticles(int limit) {

    vector<pair<int,string>> v;
    int page = 1, total_pages = 1;

    while (page <= total_pages) {

        cout << "Fetching page: " << page << endl;

        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        string res = fetchURL(url);

        if (res.empty()) break;

        json data = json::parse(res);

        total_pages = data["total_pages"];

        for (auto &a : data["data"]) {

            string name = "";

            if (!a["title"].is_null())
                name = a["title"];
            else if (!a["story_title"].is_null())
                name = a["story_title"];
            else
                continue;

            int comments = a["num_comments"].is_null() ? 0 : a["num_comments"].get<int>();

            v.push_back({comments, name});
        }

        page++;
    }

    // sort by comments DESC, then name DESC
    sort(v.begin(), v.end(), [](auto &a, auto &b) {
        if (a.first != b.first)
            return a.first > b.first;
        return a.second > b.second;
    });

    vector<string> result;

    for (int i = 0; i < limit && i < (int)v.size(); i++)
        result.push_back(v[i].second);

    return result;
}

int main() {

    int limit;
    cin >> limit;

    vector<string> ans = topArticles(limit);

    for (auto &s : ans)
        cout << s << endl;

    return 0;
}