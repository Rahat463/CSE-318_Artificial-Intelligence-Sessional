
#include "car.h"
#include "decision_tree.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <math.h>
#include <random>
#include <chrono>
#include <vector>
#include <iomanip> 
using namespace std;

const int ITER = 20;
const double TRAIN_PERCENTAGE = 0.8;
vector<Car> cars;



int main(int argc, char **argv)
{
    if (argc < 2)
    {
        cout << "Usage: ./decision_tree <input_file>" << endl;
        return 1;
    }
    string input_file = string(argv[1]);
    ifstream in(input_file);

    if (!in.is_open()) {
        cerr << "Error: Cannot open file " << input_file << endl;
        return 1;
    }

    
    string str;
    while (getline(in, str))
    {
        if (!str.empty()) {
            Car car(str);
            cars.push_back(car);
        }
    }

    in.close();

    
    vector<string> attributes = {"buying", "maint", "doors", "persons", "lug_boot", "safety"};

    
    vector<SelectionCriteria> criteria_options = {SelectionCriteria::InformationGain, SelectionCriteria::GiniImpurity};
    vector<string> criteria_names = {"Information Gain", "Gini Impurity"};

    
    enum SelectionStrategy { BEST_ATTRIBUTE, RANDOM_TOP3 };
    vector<SelectionStrategy> strategies = {BEST_ATTRIBUTE, RANDOM_TOP3};
    vector<string> strategy_names = {"Always select the best attribute",
                                              "Select one randomly from the top three attributes"};

    vector<vector<double>> average_accuracies(strategies.size(), vector<double>(criteria_options.size(), 0.0));

    const int ITERATIONS = ITER;
    const double TRAIN_RATIO = TRAIN_PERCENTAGE;

    
    mt19937 rng(42); // Fixed seed

    
    for (size_t s = 0; s < strategies.size(); ++s) {
        for (size_t c = 0; c < criteria_options.size(); ++c) {
            double total_accuracy = 0.0;

            for (int iter = 0; iter < ITERATIONS; ++iter) {
               
                vector<Car> shuffled = cars;
                shuffle(shuffled.begin(), shuffled.end(), rng);

               
                size_t train_size = static_cast<size_t>(shuffled.size() * TRAIN_RATIO);
                vector<Car> training_set(shuffled.begin(), shuffled.begin() + train_size);
                vector<Car> test_set(shuffled.begin() + train_size, shuffled.end());

             
                bool random_selection = (strategies[s] == RANDOM_TOP3);
                DecisionTree tree(criteria_options[c], random_selection);
                tree.train(training_set, attributes);

                
                int correct = 0;
                for (const auto& car : test_set) {
                    string predicted = tree.classify(car);
                    string actual = car.classification;
                    if (predicted == actual)
                        correct++;
                }

                double accuracy = static_cast<double>(correct) / test_set.size();
                // cout << "Strategy: " << strategy_names[s] << ", Criterion: " << criteria_names[c]
                //           << ", Iteration " << iter + 1 << " Accuracy: " << accuracy << endl;
                total_accuracy += accuracy;
            }

            double average_accuracy = total_accuracy / ITERATIONS;
            average_accuracies[s][c] = average_accuracy;
        }
    }

    
    

      const int col1Width = 50;
    const int col2Width = 20;
    const int col3Width = 20;

    cout<<"\t\t\t\t\t\t\t"<<"Average accuracy over 20 runs"<<endl;
    cout << setfill('-') << setw(col1Width + col2Width + col3Width + 4) << "-" << endl;
    cout << setfill(' ') << "| " 
         << setw(col1Width - 2) << left << "Attribute selection strategy"
         << "| " << setw(col2Width - 2) << left << "Information gain"
         << "| " << setw(col3Width - 2) << left << "Gini impurity"
         << " |" << endl;
    cout << setfill('-') << setw(col1Width + col2Width + col3Width + 4) << "-" << endl;

   
    for (size_t s = 0; s < strategy_names.size(); ++s) {
        cout << setfill(' ') << "| " 
             << setw(col1Width - 2) << left << strategy_names[s]
             << "| " << setw(col2Width - 2) << right << fixed << setprecision(4) 
             << (average_accuracies[s][0] * 100) << " %"
             << "| " << setw(col3Width - 2) << right << fixed << setprecision(4) 
             << (average_accuracies[s][1] * 100) << " %"
             << " |" << endl;
    }

    
    cout << setfill('-') << setw(col1Width + col2Width + col3Width + 4) << "-" << endl;

     return 0;
}
