#!/usr/bin/env python
# coding: utf-8

# In[ ]:


import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from sklearn.datasets import load_iris
from sklearn.model_selection import train_test_split, cross_val_score
from sklearn.linear_model import LogisticRegression
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import accuracy_score, f1_score
import warnings
warnings.filterwarnings('ignore')

print("✓ All imports successful!")



# In[3]:


# 2. LOAD DATASET
iris = load_iris()
X, y = iris.data, iris.target
feature_names = iris.feature_names
target_names = iris.target_names

print(f"Dataset: {X.shape[0]} samples, {X.shape[1]} features")
print(f"Features: {feature_names}")
print(f"Classes: {target_names}")

# 3. TRAIN-TEST SPLIT
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42, stratify=y
)
print(f"Train: {X_train.shape[0]} | Test: {X_test.shape[0]}")


# In[ ]:


# 4. TRAIN MODELS
# Linear Model
clf_lr = LogisticRegression(max_iter=200)
clf_lr.fit(X_train, y_train)

# Tree Model
clf_rf = RandomForestClassifier(n_estimators=50, random_state=42, max_depth=5)
clf_rf.fit(X_train, y_train)

print("✓ Both models trained")

# 5. EVALUATE
y_pred_lr = clf_lr.predict(X_test)
y_pred_rf = clf_rf.predict(X_test)

acc_lr = accuracy_score(y_test, y_pred_lr)
acc_rf = accuracy_score(y_test, y_pred_rf)

print(f"Logistic Regression - Test Accuracy: {acc_lr:.3f}")
print(f"Random Forest - Test Accuracy: {acc_rf:.3f}")

# 6. CROSS-VALIDATION
cv_lr = cross_val_score(clf_lr, X, y, cv=5)
cv_rf = cross_val_score(clf_rf, X, y, cv=5)

print(f"Logistic Regression CV: {cv_lr.mean():.3f} (±{cv_lr.std():.3f})")
print(f"Random Forest CV: {cv_rf.mean():.3f} (±{cv_rf.std():.3f})")


# In[5]:


# 7. FEATURE IMPORTANCE ANALYSIS
print("="*50)
print("FEATURE IMPORTANCE ANALYSIS")
print("="*50)

# Linear Model Coefficients
coef_abs = np.abs(clf_lr.coef_[0])
lr_importance = pd.DataFrame({
    'Feature': feature_names,
    'Importance': coef_abs
}).sort_values('Importance', ascending=False)

print("\nLogistic Regression (Coefficients):")
print(lr_importance)

# Tree Model Feature Importance
rf_importance = pd.DataFrame({
    'Feature': feature_names,
    'Importance': clf_rf.feature_importances_
}).sort_values('Importance', ascending=False)

print("\nRandom Forest (Feature Importance):")
print(rf_importance)


# In[6]:


# 8. VISUALIZE FEATURE IMPORTANCE
fig, axes = plt.subplots(1, 2, figsize=(12, 5))

# Plot 1: Logistic Regression
axes[0].barh(lr_importance['Feature'], lr_importance['Importance'], color='steelblue')
axes[0].set_xlabel('Absolute Coefficient')
axes[0].set_title('Logistic Regression Feature Importance')
axes[0].grid(axis='x', alpha=0.3)

# Plot 2: Random Forest
axes[1].barh(rf_importance['Feature'], rf_importance['Importance'], color='forestgreen')
axes[1].set_xlabel('Importance Score')
axes[1].set_title('Random Forest Feature Importance')
axes[1].grid(axis='x', alpha=0.3)

plt.tight_layout()
plt.savefig('feature_importance.png', dpi=150, bbox_inches='tight')
plt.show()

print("✓ Feature importance plots saved!")



# In[7]:


# 9. INTERACTIVE EXPLORATION WITH IPYWIDGETS
print("\n" + "="*50)
print("INTERACTIVE FEATURE EXPLORATION")
print("="*50)

try:
    from ipywidgets import interact, IntSlider, Dropdown
    import ipywidgets as widgets

    # Interactive: Select feature and see statistics
    @interact(feature_idx=IntSlider(min=0, max=3, step=1, description='Feature:'))
    def explore_feature(feature_idx):
        feat_name = feature_names[feature_idx]
        feat_data = X[:, feature_idx]

        print(f"\n{feat_name.upper()}")
        print(f"  Min: {feat_data.min():.2f}")
        print(f"  Max: {feat_data.max():.2f}")
        print(f"  Mean: {feat_data.mean():.2f}")
        print(f"  Std: {feat_data.std():.2f}")
        print(f"  LR Importance: {lr_importance.iloc[feature_idx]['Importance']:.3f}")
        print(f"  RF Importance: {rf_importance.iloc[feature_idx]['Importance']:.3f}")

    print("\n✓ Widget created! Use slider above to explore features.")

except ImportError:
    print("\nipywidgets not installed. Install with: pip install ipywidgets")
    print("Manual exploration below:")

    # Manual version (if widgets not available)
    for i, feat in enumerate(feature_names):
        feat_data = X[:, i]
        print(f"\n{feat}:")
        print(f"  Min: {feat_data.min():.2f}, Max: {feat_data.max():.2f}")
        print(f"  Mean: {feat_data.mean():.2f}, Std: {feat_data.std():.2f}")


# In[8]:


# 10. INTERACTIVE MODEL COMPARISON
print("\n" + "="*50)
print("INTERACTIVE MODEL COMPARISON")
print("="*50)

try:
    @interact(model=Dropdown(
        options={'Logistic Regression': 'lr', 'Random Forest': 'rf'},
        description='Model:'))
    def compare_models(model):
        if model == 'lr':
            acc = acc_lr
            cv = cv_lr
            imp = lr_importance
            model_name = "Logistic Regression"
        else:
            acc = acc_rf
            cv = cv_rf
            imp = rf_importance
            model_name = "Random Forest"

        print(f"\n{model_name}")
        print(f"  Test Accuracy: {acc:.3f}")
        print(f"  CV Mean: {cv.mean():.3f} (±{cv.std():.3f})")
        print(f"\nTop 3 Important Features:")
        for idx, row in imp.head(3).iterrows():
            print(f"  {row['Feature']}: {row['Importance']:.3f}")

    print("\n✓ Interactive model comparison ready!")

except Exception as e:
    print(f"\nManual comparison (widgets not available):\n{e}")
    print("\nLogistic Regression: Acc={:.3f}, CV={:.3f}±{:.3f}".format(acc_lr, cv_lr.mean(), cv_lr.std()))
    print("Random Forest: Acc={:.3f}, CV={:.3f}±{:.3f}".format(acc_rf, cv_rf.mean(), cv_rf.std()))


# In[9]:


# 11. FEATURE IMPORTANCE RANKING TABLE
print("\n" + "="*50)
print("FEATURE IMPORTANCE RANKINGS")
print("="*50)

ranking = pd.DataFrame({
    'Feature': feature_names,
    'LR_Rank': lr_importance.reset_index(drop=True).index + 1,
    'RF_Rank': rf_importance.reset_index(drop=True).index + 1
})

# Add rankings based on sorted order
ranking['LR_Rank'] = ranking['Feature'].map(dict(zip(lr_importance['Feature'], range(1, 5))))
ranking['RF_Rank'] = ranking['Feature'].map(dict(zip(rf_importance['Feature'], range(1, 5))))
ranking['Avg_Rank'] = (ranking['LR_Rank'] + ranking['RF_Rank']) / 2
ranking = ranking.sort_values('Avg_Rank')

print("\nFeature Ranking Comparison:")
print(ranking[['Feature', 'LR_Rank', 'RF_Rank', 'Avg_Rank']])

print("\n✓ Petal features ranked high by both models!")


# In[10]:


# --- Hyperparameter Tuning with GridSearchCV and RandomizedSearchCV ---

from sklearn.model_selection import GridSearchCV, RandomizedSearchCV

# (1) Define parameter grids
param_grid = {
    'C': [0.01, 0.1, 1, 10],   # Regularization for Logistic Regression
    'max_iter': [100, 200]
}
rf_grid = {
    'max_depth': [3, 5, 7, None],
    'n_estimators': [10, 50, 100]
}

# (2) Interactive tuning for Logistic Regression with GridSearchCV
@interact(
    cv_folds=IntSlider(3, 2, 10, 1, description="CV folds:"),
)
def demo_gridsearch_lr(cv_folds=3):
    grid = GridSearchCV(LogisticRegression(), param_grid, cv=cv_folds, scoring='accuracy', n_jobs=-1)
    grid.fit(X_train, y_train)
    print(f"Best params: {grid.best_params_}")
    print(f"Best CV accuracy: {grid.best_score_:.3f}")
    # Evaluate on test set
    test_score = grid.score(X_test, y_test)
    print(f"Test set accuracy: {test_score:.3f}")

# (3) Interactive tuning for Random Forest with RandomizedSearchCV
from scipy.stats import randint

rf_dist = {
    'max_depth': randint(2, 10),
    'n_estimators': randint(10, 100)
}

@interact(
    n_iter=IntSlider(5, 2, 20, 1, description="Random tries:"),
    cv_folds=IntSlider(3, 2, 10, 1, description="CV folds:")
)
def demo_randomsearch_rf(n_iter=5, cv_folds=3):
    random_search = RandomizedSearchCV(
        RandomForestClassifier(random_state=42),
        rf_dist,
        n_iter=n_iter,
        cv=cv_folds,
        scoring='accuracy',
        n_jobs=-1,
        random_state=42
    )
    random_search.fit(X_train, y_train)
    print(f"Best params: {random_search.best_params_}")
    print(f"Best CV accuracy: {random_search.best_score_:.3f}")
    # Evaluate on test
    test_score = random_search.score(X_test, y_test)
    print(f"Test set accuracy: {test_score:.3f}")


# In[ ]:




