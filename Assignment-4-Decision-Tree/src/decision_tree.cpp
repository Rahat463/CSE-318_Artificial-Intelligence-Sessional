
#include "decision_tree.h"
#include <cmath>
#include <algorithm>
#include <map>
#include <cassert>
#include <random>
#include <chrono>
using namespace std;


DecisionTree::DecisionTree(SelectionCriteria crit, bool random_selection)
    : root(nullptr), criteria(crit), random_selection_strategy(random_selection) {}


void DecisionTree::train(const vector<Car>& training_data, const vector<string>& attributes) {
    
    root = build_tree(training_data, attributes, training_data);
}


string DecisionTree::classify(const Car& car) const {
    TreeNode* node = root.get();
    while (!node->is_leaf) {
        string attr_value;
        if (node->attribute == "buying") attr_value = car.buying;
        else if (node->attribute == "maint") attr_value = car.maint;
        else if (node->attribute == "doors") attr_value = car.doors;
        else if (node->attribute == "persons") attr_value = car.persons;
        else if (node->attribute == "lug_boot") attr_value = car.lug_boot;
        else if (node->attribute == "safety") attr_value = car.safety;
        else {
            
            return plurality_class({});
        }

        if (node->children.find(attr_value) == node->children.end()) {
            
            return plurality_class({});
        }

        node = node->children.at(attr_value).get();
    }
    return node->classification;
}


double DecisionTree::calculate_entropy(const vector<Car>& data) const {
    map<string, int> freq;
    for (const auto& car : data) {
        freq[car.classification]++;
    }

    double entropy = 0.0;
    int total = data.size();
    for (const auto& [cls, count] : freq) {
        double p = static_cast<double>(count) / total;
        if (p > 0)
            entropy -= p * log2(p);
    }
    return entropy;
}


double DecisionTree::calculate_gini(const vector<Car>& data) const {
    map<string, int> freq;
    for (const auto& car : data) {
        freq[car.classification]++;
    }

    double gini = 1.0;
    int total = data.size();
    for (const auto& [cls, count] : freq) {
        double p = static_cast<double>(count) / total;
        gini -= p * p;
    }
    return gini;
}


double DecisionTree::information_gain(const vector<Car>& data, const string& attribute) const {
    double total_entropy = calculate_entropy(data);
    map<string, vector<Car>> partitions;

    for (const auto& car : data) {
        string key;
        if (attribute == "buying") key = car.buying;
        else if (attribute == "maint") key = car.maint;
        else if (attribute == "doors") key = car.doors;
        else if (attribute == "persons") key = car.persons;
        else if (attribute == "lug_boot") key = car.lug_boot;
        else if (attribute == "safety") key = car.safety;
        else continue; 

        partitions[key].push_back(car);
    }

    double remainder = 0.0;
    int total = data.size();
    for (const auto& [key, subset] : partitions) {
        double subset_entropy = calculate_entropy(subset);
        remainder += (static_cast<double>(subset.size()) / total) * subset_entropy;
    }

    return total_entropy - remainder;
}


double DecisionTree::gini_impurity(const vector<Car>& data, const string& attribute) const {
    double total_gini = 0.0;
    map<string, vector<Car>> partitions;

    for (const auto& car : data) {
        string key;
        if (attribute == "buying") key = car.buying;
        else if (attribute == "maint") key = car.maint;
        else if (attribute == "doors") key = car.doors;
        else if (attribute == "persons") key = car.persons;
        else if (attribute == "lug_boot") key = car.lug_boot;
        else if (attribute == "safety") key = car.safety;
        else continue; 

        partitions[key].push_back(car);
    }

    int total = data.size();
    for (const auto& [key, subset] : partitions) {
        double subset_gini = calculate_gini(subset);
        total_gini += (static_cast<double>(subset.size()) / total) * subset_gini;
    }

    return total_gini;
}


string DecisionTree::plurality_class(const vector<Car>& data) const {
    map<string, int> freq;
    for (const auto& car : data) {
        freq[car.classification]++;
    }

    string plurality;
    int max_count = -1;
    for (const auto& [cls, count] : freq) {
        if (count > max_count) {
            max_count = count;
            plurality = cls;
        }
    }
    return plurality;
}


string DecisionTree::select_best_attribute(const vector<Car>& data, const vector<string>& attributes) const {
    double best_score = (criteria == SelectionCriteria::InformationGain) ? -1e9 : 1e9;
    string best_attribute = "";

    for (const auto& attr : attributes) {
        double score;
        if (criteria == SelectionCriteria::InformationGain) {
            score = information_gain(data, attr);
            if (score > best_score) {
                best_score = score;
                best_attribute = attr;
            }
        }
        else { 
            score = gini_impurity(data, attr);
            if (score < best_score) {
                best_score = score;
                best_attribute = attr;
            }
        }
    }

    return best_attribute;
}


vector<pair<string, double>> DecisionTree::get_top_three_attributes(const vector<Car>& data, const vector<string>& attributes) const {
    vector<pair<string, double>> scores;

    for (const auto& attr : attributes) {
        double score;
        if (criteria == SelectionCriteria::InformationGain) {
            score = information_gain(data, attr);
        }
        else { 
            score = gini_impurity(data, attr);
        }
        scores.emplace_back(attr, score);
    }

    
    if (criteria == SelectionCriteria::InformationGain) {
        sort(scores.begin(), scores.end(),
                  [](const pair<string, double>& a, const pair<string, double>& b) -> bool {
                      return a.second > b.second;
                  });
    }
    else { 
        sort(scores.begin(), scores.end(),
                  [](const pair<string, double>& a, const pair<string, double>& b) -> bool {
                      return a.second < b.second;
                  });
    }

    
    if (scores.size() > 3)
        scores.resize(3);

    return scores;
}


unique_ptr<TreeNode> DecisionTree::build_tree(const vector<Car>& data, const vector<string>& attributes, const vector<Car>& parent_examples) const {
    auto node = make_unique<TreeNode>();

 
    bool all_same = true;
    string first_class = data.empty() ? "" : data[0].classification;
    for (const auto& car : data) {
        if (car.classification != first_class) {
            all_same = false;
            break;
        }
    }

    if (all_same) {
        node->is_leaf = true;
        node->classification = first_class;
        return node;
    }

    if (attributes.empty()) {
        node->is_leaf = true;
        node->classification = plurality_class(data);
        return node;
    }

    string best_attribute;
    if (random_selection_strategy) {
       
        auto top_three = get_top_three_attributes(data, attributes);

        
        unsigned seed = chrono::system_clock::now().time_since_epoch().count();
        mt19937 generator(seed);
        uniform_int_distribution<int> distribution(0, top_three.size() - 1);
        int selected = distribution(generator);
        best_attribute = top_three[selected].first;
    }
    else {
        best_attribute = select_best_attribute(data, attributes);
    }

    node->attribute = best_attribute;

    
    vector<string> unique_values;
    for (const auto& car : data) {
        string val;
        if (best_attribute == "buying") val = car.buying;
        else if (best_attribute == "maint") val = car.maint;
        else if (best_attribute == "doors") val = car.doors;
        else if (best_attribute == "persons") val = car.persons;
        else if (best_attribute == "lug_boot") val = car.lug_boot;
        else if (best_attribute == "safety") val = car.safety;
        else continue;

        if (find(unique_values.begin(), unique_values.end(), val) == unique_values.end()) {
            unique_values.push_back(val);
        }
    }

    
    for (const auto& val : unique_values) {
       
        vector<Car> subset;
        for (const auto& car : data) {
            string car_val;
            if (best_attribute == "buying") car_val = car.buying;
            else if (best_attribute == "maint") car_val = car.maint;
            else if (best_attribute == "doors") car_val = car.doors;
            else if (best_attribute == "persons") car_val = car.persons;
            else if (best_attribute == "lug_boot") car_val = car.lug_boot;
            else if (best_attribute == "safety") car_val = car.safety;
            else continue;

            if (car_val == val) {
                subset.push_back(car);
            }
        }

        
        if (subset.empty()) {
            string plurality = plurality_class(parent_examples);
            node->children[val] = make_unique<TreeNode>();
            node->children[val]->is_leaf = true;
            node->children[val]->classification = plurality;
            continue;
        }

        
        vector<string> remaining_attributes = attributes;
        remaining_attributes.erase(remove(remaining_attributes.begin(), remaining_attributes.end(), best_attribute), remaining_attributes.end());

        
        node->children[val] = build_tree(subset, remaining_attributes, data);
    }

    return node;
}
