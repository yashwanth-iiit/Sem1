# Wine Classification: Logistic Regression vs Random Forest

## Project Overview
This project compares two machine learning classifiers—**Logistic Regression** and **Random Forest**—on the Wine dataset from scikit-learn. The analysis includes comprehensive model evaluation, feature importance analysis, and hyperparameter tuning to identify the best-performing model.

---

## 📊 Dataset Information

**Source:** scikit-learn Wine dataset

**Characteristics:**
- **Samples:** 178
- **Features:** 13 physicochemical properties
- **Target Classes:** 3 wine cultivars (class_0, class_1, class_2)

**Features:**
1. alcohol
2. malic_acid
3. ash
4. alcalinity_of_ash
5. magnesium
6. total_phenols
7. flavanoids
8. nonflavanoid_phenols
9. proanthocyanins
10. color_intensity
11. hue
12. od280/od315_of_diluted_wines
13. proline

---

## 🔬 Methodology

### 1. Data Preparation
- **Train-Test Split:** 80-20 ratio (142 training, 36 test samples)
- **Stratification:** Maintained class distribution across splits
- **Random State:** 69 for reproducibility

### 2. Initial Model Training

#### Logistic Regression
```python
Parameters: max_iter=50
```

#### Random Forest Classifier
```python
Parameters: n_estimators=10, max_depth=5, random_state=69
```

### 3. Evaluation Metrics
- **Accuracy Score:** Overall classification accuracy
- **F1-Score:** Macro-averaged F1 for multi-class performance
- **Cross-Validation:** 5-fold CV for robust evaluation

### 4. Feature Importance Analysis
- **Logistic Regression:** Absolute coefficient magnitudes
- **Random Forest:** Gini importance scores
- **Visualization:** Horizontal bar charts comparing both models

### 5. Hyperparameter Tuning

#### Logistic Regression - GridSearchCV
```python
param_grid = {
    'penalty': ['l2'],
    'solver': ['lbfgs'],
    'C': [0.01, 0.1, 1, 10, 100],
    'max_iter': [200, 500, 1000]
}
```

#### Random Forest - GridSearchCV
```python
param_grid = {
    'n_estimators': [50, 100, 200],
    'max_depth': [None, 3, 5, 7, 10],
    'min_samples_split': [2, 5, 10],
    'min_samples_leaf': [1, 2, 4],
    'max_features': ['sqrt', 'log2', None]
}
```

---

## 📈 Results

### Initial Performance (Before Tuning)

| Model | Test Accuracy | F1-Score | CV Score (Mean ± Std) |
|-------|--------------|----------|----------------------|
| Logistic Regression | 97.22% | 97.40% | 93.32% ± 4.83% |
| Random Forest | 94.44% | 94.84% | 97.22% ± 3.51% |

### Optimized Performance (After Tuning)

| Model | Test Accuracy | F1-Score | Best Parameters |
|-------|--------------|----------|-----------------|
| Logistic Regression | **97.22%** | **97.40%** | C=0.1, solver='lbfgs', max_iter=200 |
| Random Forest | **100.00%** | **100.00%** | n_estimators=50, max_depth=None, min_samples_split=5 |

### Performance Improvement
- **Logistic Regression:** same performance (tuning improved consistency)
- **Random Forest:** +5.16% F1-score, +5.56% accuracy (significant improvement)

---

## 🎯 Feature Importance Analysis

### Top 5 Features - Logistic Regression
1. **color_intensity** (0.3246)
2. **flavanoids** (0.3167)
3. **malic_acid** (0.2549)
4. **od280/od315_of_diluted_wines** (0.2525)
5. **alcalinity_of_ash** (0.1712)

### Top 5 Features - Random Forest
1. **color_intensity** (0.2124)
2. **alcohol** (0.1602)
3. **proline** (0.1112)
4. **flavanoids** (0.1045)
5. **total_phenols** (0.1014)

### Key Observations
- ✅ **Agreement:** Both models identify `color_intensity` as the most important feature
- ⚠️ **Divergence:** 
  - Logistic Regression emphasizes `malic_acid` and `alcalinity_of_ash`
  - Random Forest prioritizes `alcohol` and `proline`
- 📊 **Interpretation:** Different models capture complementary aspects of wine classification

---

## 🏆 Final Conclusions

### Best Model: **Random Forest Classifier**

**Reasons:**
1. **Perfect Classification:** Achieved 100% accuracy on test set after tuning
2. **Strong Cross-Validation:** 97.22% CV score indicates robust generalization
3. **Optimal Hyperparameters:** Unrestricted tree depth with ensemble size of 50

### Model Comparison Summary

| Aspect | Logistic Regression | Random Forest | Winner |
|--------|-------------------|--------------|---------|
| **Accuracy** | 97.22% | 100.00% | 🏆 RF |
| **F1-Score** | 97.40% | 100.00% | 🏆 RF |
| **Interpretability** | High | Medium | 🏆 LR |
| **Training Speed** | Fast | Slower | 🏆 LR |
| **Overfitting Risk** | Low | Medium | 🏆 LR |

### Recommendations

**For Production Use:**
- **Choose Random Forest** if maximum accuracy is critical
- **Choose Logistic Regression** if interpretability and speed are priorities

**Feature Engineering Insights:**
- Focus on `color_intensity` (universally important)
- Consider interaction effects between `flavanoids` and `phenols`
- `alcohol` and `proline` provide complementary information

---

## 📁 Project Structure

```
.
├── 2025201028.ipynb           # Main Jupyter notebook with analysis
└── README.md                   # This file
```

---

## 🛠️ Technologies Used

- **Python 3.13.7**
- **Libraries:**
  - `numpy` - Numerical computations
  - `pandas` - Data manipulation
  - `matplotlib` - Data visualization
  - `scikit-learn` - Machine learning models and utilities

---

## 🚀 How to Run

1. **Clone or download the project files**

2. **Install required dependencies:**
```bash
pip install numpy pandas matplotlib scikit-learn
```

3. **Open and run the Jupyter notebook:**
```bash
jupyter notebook 2025201028.ipynb
```

4. **Execute cells sequentially** to reproduce the analysis

---

## 📊 Key Visualizations

The project generates a comprehensive feature importance comparison plot (`feature_importance.png`) showing:
- Side-by-side horizontal bar charts
- Logistic Regression coefficients (left)
- Random Forest importance scores (right)
- Clear ranking of all 13 features

---

## 👨‍💻 Author

**Student ID:** 2025201028

**Student Name:** Yashwanth B K

**Course:** SSD

**Date:** November 18th, 2025

---