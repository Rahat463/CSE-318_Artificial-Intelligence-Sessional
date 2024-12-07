
#ifndef DECISION_TREE_H
#define DECISION_TREE_H

#include "car.h"
#include <string>
#include <vector>
#include <map>
#include <memory>
using namespace std;

enum class SelectionCriteria {
    InformationGain,
    GiniImpurity
};


struct TreeNode {
    bool is_leaf;
    string classification; 
    string attribute;     
    map<string, unique_ptr<TreeNode>> children;

    TreeNode() : is_leaf(false), classification(""), attribute("") {}
};

class DecisionTree {
public:
    DecisionTree(SelectionCriteria criteria, bool random_selection = false);
    void train(const vector<Car>& training_data, const vector<string>& attributes);
    string classify(const Car& car) const;

private:
    unique_ptr<TreeNode> root;
    SelectionCriteria criteria;
    bool random_selection_strategy;

    
    double calculate_entropy(const vector<Car>& data) const;
    double calculate_gini(const vector<Car>& data) const;
    double information_gain(const vector<Car>& data, const string& attribute) const;
    double gini_impurity(const vector<Car>& data, const string& attribute) const;
    string plurality_class(const vector<Car>& data) const;

    
    unique_ptr<TreeNode> build_tree(const vector<Car>& data, const vector<string>& attributes, const vector<Car>& parent_examples) const;

    
    string select_best_attribute(const vector<Car>& data, const vector<string>& attributes) const;
    vector<pair<string, double>> get_top_three_attributes(const vector<Car>& data, const vector<string>& attributes) const;
};

#endif 
