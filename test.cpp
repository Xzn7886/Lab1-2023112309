#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <cctype>
#include <windows.h>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <queue>
#include <climits>
#include <algorithm>
#include <functional>
#include <cmath>
#include <set>
using namespace std;

// 全局有向图
map<string, map<string, int>> graph;
// 单词出现频率
map<string, int> wordFreq;
// 节点出度
map<string, int> outDegree;


string processWord(const string& word) {
    string res;
    for (char c : word) {
        if (isalpha(c))
            res += tolower(c);
    }
    return res;
}

// ===================== 功能1：查询桥接词 =====================
string queryBridgeWords(string word1, string word2) {
    word1 = processWord(word1);
    word2 = processWord(word2);

    if (graph.find(word1) == graph.end() || graph.find(word2) == graph.end()) {
        return "No " + word1 + " or " + word2 + " in the graph!";
    }

    vector<string> bridges;
    for (const auto& edge1 : graph[word1]) {
        string word3 = edge1.first;
        if (graph[word3].count(word2)) {
            bridges.push_back(word3);
        }
    }

    if (bridges.empty()) {
        return "No bridge words from " + word1 + " to " + word2 + "!";
    }

    string result = "The bridge words from " + word1 + " to " + word2 + " are: ";
    for (size_t i = 0; i < bridges.size(); ++i) {
        if (i != 0) result += ", ";
        result += bridges[i];
    }
    result += ".";
    return result;
}

// 获取桥接词列表
vector<string> getBridgeList(string word1, string word2) {
    word1 = processWord(word1);
    word2 = processWord(word2);
    vector<string> bridges;

    if (graph.count(word1) && graph.count(word2)) {
        for (const auto& e : graph[word1]) {
            string w3 = e.first;
            if (graph[w3].count(word2)) bridges.push_back(w3);
        }
    }
    return bridges;
}

// ===================== 功能2：生成新文本 =====================
string generateNewText(string inputText) {
    vector<string> words;
    stringstream ss(inputText);
    string w;

    while (ss >> w) {
        string clean = processWord(w);
        if (!clean.empty()) words.push_back(clean);
    }

    if (words.size() <= 1) return inputText;

    string result;
    result += words[0];

    for (int i = 0; i < (int)words.size() - 1; ++i) {
        string a = words[i];
        string b = words[i + 1];
        vector<string> bridges = getBridgeList(a, b);

        if (!bridges.empty()) {
            int idx = rand() % bridges.size();
            result += " " + bridges[idx];
        }
        result += " " + b;
    }
    return result;
}

// ===================== 功能3：最短路径查询 =====================
string calcShortestPath(string word1, string word2 = "") {
    string s = processWord(word1);
    string e = processWord(word2);
    string result;

    if (graph.find(s) == graph.end()) {
        return "No " + s + " in the graph!";
    }

    map<string, int> dist;
    map<string, vector<string>> pre;

    for (auto& p : graph) {
        dist[p.first] = INT_MAX;
        pre[p.first] = {};
    }
    dist[s] = 0;

    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;
    pq.emplace(0, s);

    while (!pq.empty()) {
        auto top = pq.top();
        pq.pop();
        int d = top.first;
        string u = top.second;
        
        if (d > dist[u]) continue;

        for (auto& edge : graph[u]) {
            string v = edge.first;
            int w = edge.second;
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pre[v].clear();
                pre[v].push_back(u);
                pq.emplace(dist[v], v);
            } else if (dist[v] == d + w) {
                pre[v].push_back(u);
            }
        }
    }

    // 情况1：只输入1个单词
    if (word2.empty()) {
        result += "\n==================================================\n";
        result += "Shortest paths from \"" + s + "\" to ALL nodes:\n";
        result += "==================================================\n";

        for (auto& target : graph) {
            string t = target.first;
            if (t == s) continue;

            result += "\n[" + s + " → " + t + "]\n";
            if (dist[t] == INT_MAX) {
                result += "  → Unreachable\n";
                continue;
            }

            vector<vector<string>> paths;
            vector<string> path;
            function<void(string)> dfs = [&](string cur) {
                path.push_back(cur);
                if (cur == s) {
                    reverse(path.begin(), path.end());
                    paths.push_back(path);
                    reverse(path.begin(), path.end());
                    path.pop_back();
                    return;
                }
                for (auto& p : pre[cur]) dfs(p);
                path.pop_back();
            };
            dfs(t);

            result += "  Length: " + to_string(dist[t]) + "\n";
            for (int i = 0; i < paths.size(); i++) {
                result += "  Path " + to_string(i + 1) + ": ";
                for (size_t j = 0; j < paths[i].size(); j++) {
                    if (j) result += " → ";
                    result += paths[i][j];
                }
                result += "\n";
            }
        }
        return result;
    }

    // 情况2：输入2个单词
    if (graph.find(e) == graph.end()) {
        return "No " + e + " in the graph!";
    }
    if (dist[e] == INT_MAX) {
        return "The two words are unreachable!";
    }

    vector<vector<string>> allPaths;
    vector<string> path;
    function<void(string)> dfs = [&](string cur) {
        path.push_back(cur);
        if (cur == s) {
            reverse(path.begin(), path.end());
            allPaths.push_back(path);
            reverse(path.begin(), path.end());
            path.pop_back();
            return;
        }
        for (auto& p : pre[cur]) dfs(p);
        path.pop_back();
    };
    dfs(e);

    result += "\n==========================================\n";
    result += "Shortest path length: " + to_string(dist[e]) + "\n";
    result += "All shortest paths:\n";
    for (size_t i = 0; i < allPaths.size(); ++i) {
        result += "Path " + to_string(i + 1) + ": ";
        for (size_t j = 0; j < allPaths[i].size(); ++j) {
            if (j > 0) result += " → ";
            result += allPaths[i][j];
        }
        result += "\n";
    }
    result += "==========================================\n";
    return result;
}

// ===================== 功能4：PageRank计算 =====================
string calcPageRank(double d = 0.85, double eps = 1e-6, int maxIter = 1000) {
    int N = graph.size();
    if (N == 0) return "图中无节点！";

    map<string, vector<string>> inLinks;
    for (auto& from : graph) {
        string u = from.first;
        for (auto& to : from.second) {
            inLinks[to.first].push_back(u);
        }
    }

    int totalFreq = 0;
    for (auto& p : wordFreq) totalFreq += p.second;
    map<string, double> pr, newPR;
    for (auto& node : graph) {
        string u = node.first;
        pr[u] = (double)wordFreq[u] / totalFreq;
        newPR[u] = 0.0;
    }

    for (int iter = 0; iter < maxIter; ++iter) {
        double diff = 0.0;
        double sinkPR = 0.0;

        for (auto& node : graph) {
            string u = node.first;
            if (outDegree[u] == 0) sinkPR += pr[u];
        }

        for (auto& node : graph) {
            string u = node.first;
            newPR[u] = (1 - d) / N + d * (sinkPR / N);
            for (string v : inLinks[u]) {
                newPR[u] += d * pr[v] / outDegree[v];
            }
            diff += fabs(newPR[u] - pr[u]);
        }

        pr.swap(newPR);
        if (diff < eps) break;
    }

    vector<pair<string, double>> sortedPR(pr.begin(), pr.end());
    sort(sortedPR.begin(), sortedPR.end(), [](pair<string, double>& a, pair<string, double>& b) {
        return a.second > b.second;
    });

    string result;
    result += "\n==================================================\n";
    result += "PageRank 计算结果（阻尼因子 d = " + to_string(d) + "）\n";
    result += "==================================================\n";
    result += "排名\t单词\t\tPR值\n";
    result += "--------------------------------------------------\n";
    for (size_t i = 0; i < sortedPR.size(); ++i) {
        result += to_string(i+1) + "\t" + sortedPR[i].first + "\t\t" + to_string(sortedPR[i].second).substr(0, 8) + "\n";
    }
    result += "==================================================\n";
    return result;
}

// ===================== 功能5：随机遍历 =====================
string randomTraversal() {
    if (graph.empty()) return "图中无节点！";

    vector<string> allNodes;
    for (auto& p : graph) allNodes.push_back(p.first);
    string cur = allNodes[rand() % allNodes.size()];

    vector<string> path;
    set<pair<string, string>> edges;
    path.push_back(cur);

    cout << "\n开始随机遍历：" << endl;
    cout << "当前路径：" << cur;

    while (true) {
        // 无出边 → 停止
        if (outDegree[cur] == 0) {
            cout << "\n停止：当前节点没有出边" << endl;
            break;
        }

        // 随机选下一个节点
        vector<string> nextNodes;
        for (auto& e : graph[cur]) nextNodes.push_back(e.first);
        string next = nextNodes[rand() % nextNodes.size()];

        // 核心：检测到重复边，先加入最后节点，再停止
        if (edges.count({cur, next})) {
            cur = next;
            path.push_back(cur);
            cout << " → " << cur;
            cout << "\n停止：出现重复边 " << path[path.size()-2] << " → " << cur << endl;
            break;
        }

        // 正常遍历
        edges.insert({cur, next});
        cur = next;
        path.push_back(cur);
        cout << " → " << cur;
    }

    // 拼接结果
    string result;
    result += "\n==================================================\n";
    result += "随机遍历完成！\n";
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) result += " ";
        result += path[i];
    }
    result += "\n==================================================\n";

    // 写入指定路径
    ofstream fout("D:\\alienation\\Vscodes\\RG lab1\\output.txt");
    for (size_t i = 0; i < path.size(); i++) {
        if (i > 0) fout << " ";
        fout << path[i];
    }
    fout.close();

    result += " 路径已保存到: D:\\alienation\\Vscodes\\RG lab1\\output.txt\n";
    return result;
}

// ===================== 主函数 =====================
int main() {
    SetConsoleOutputCP(65001);
    srand((unsigned)time(NULL));

    ifstream file("D:\\alienation\\Vscodes\\RG lab1\\Easy Test.txt");
    if (!file.is_open()) {
        cerr << "错误：无法打开 input.txt" << endl;
        system("pause");
        return 1;
    }

    vector<string> words;
    string token;
    while (file >> token) {
        string w = processWord(token);
        if (!w.empty()) {
            words.push_back(w);
            wordFreq[w]++;
        }
    }
    file.close();

    for (size_t i = 0; i < words.size() - 1; ++i) {
        graph[words[i]][words[i + 1]]++;
        outDegree[words[i]]++;
    }
    for (auto& node : graph) {
        if (outDegree.find(node.first) == outDegree.end()) outDegree[node.first] = 0;
    }

    // 修复2：恢复正确的DOT语法，现在可以正常查看图形！
    ofstream dotFile("D:\\alienation\\Vscodes\\RG lab1\\graph.dot");
    dotFile << "digraph G {\n    rankdir=TB;\n    node [shape=ellipse];\n    edge [fontsize=12];\n";
    for (const auto& from : graph) {
        for (const auto& to : from.second) {
            dotFile << "    \"" << from.first << "\" -> \"" << to.first << "\" [label=\"" << to.second << "\"];\n";
        }
    }
    dotFile << "}\n";
    dotFile.close();

    cout << "==================================================" << endl;
    cout << " 有向图生成成功！graph.dot 已保存" << endl;
    cout << "==================================================" << endl;

    while (true) {
        cout << "\n请选择功能：" << endl;
        cout << "  0 → 退出程序" << endl;
        cout << "  1 → 查询桥接词" << endl;
        cout << "  2 → 插入桥接词生成新文本" << endl;
        cout << "  3 → 查询最短路径" << endl;
        cout << "  4 → 计算PageRank" << endl;
        cout << "  5 → 随机遍历" << endl;

        cout << "==================================================" << endl;
        cout << "请输入选项：";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "输入错误，请重新选择！" << endl;
            continue;
        }

        if (choice == 0) {
            cout << "程序已退出！" << endl;
            break;
        }
        else if (choice == 1) {
            cout << "\n===== 桥接词查询模式 =====" << endl;
            cin.ignore();
            while (true) {
                cout << "\n请输入两个单词：";
                string w1, w2;
                cin >> w1;
                if (w1 == "q") { cout << "返回主菜单！" << endl; break; }
                cin >> w2;
                cout << "  " << queryBridgeWords(w1, w2) << endl;
            }
        }
        else if (choice == 2) {
            cout << "\n===== 生成新文本模式 =====" << endl;
            cin.ignore();
            while (true) {
                cout << "\n请输入句子：";
                string input;
                getline(cin, input);
                if (input == "q") { cout << "返回主菜单！" << endl; break; }
                string output = generateNewText(input);
                cout << " 生成结果：" << output << endl;
            }
        }
        else if (choice == 3) {
            cout << "\n===== 最短路径查询 =====" << endl;
            cout << "输入 1 个单词 → 输出到所有单词的最短路径" << endl;
            cout << "输入 2 个单词 → 输出点对点最短路径" << endl;
            cin.ignore();

            while (true) {
                cout << "\n请输入：";
                string line;
                getline(cin, line);

                if (line == "q") {
                    cout << "返回主菜单！" << endl;
                    break;
                }

                stringstream ss(line);
                vector<string> inputWords;
                string w;
                while (ss >> w) inputWords.push_back(w);

                if (inputWords.size() == 1) {
                    cout << calcShortestPath(inputWords[0]) << endl;
                }
                else if (inputWords.size() >= 2) {
                    cout << calcShortestPath(inputWords[0], inputWords[1]) << endl;
                }
                else {
                    cout << "请输入有效单词！" << endl;
                }
            }
        }
        else if (choice == 4) {
            cout << "\n===== PageRank 计算 =====" << endl;
            cin.ignore();
            while (true) {
                cout << "\n请输入阻尼因子 d（0~1）：";
                string dStr;
                getline(cin, dStr);
                if (dStr == "q") { cout << "返回主菜单！" << endl; break; }

                double d = 0.85;
                if (!dStr.empty()) {
                    try { d = stod(dStr); }
                    catch (...) { cout << "输入无效，使用默认值 0.85" << endl; d = 0.85; }
                }
                if (d < 0 || d > 1) { cout << "d 必须在 0~1 之间，使用默认值 0.85" << endl; d = 0.85; }

                cout << calcPageRank(d) << endl;
            }
        }
        else if (choice == 5) {
            cout << "\n===== 随机遍历功能 =====" << endl;
            cout << randomTraversal() << endl;
        }
        else {
            cout << "无效选项，请重新输入！" << endl;
        }
    }

    system("pause");
    return 0;
}