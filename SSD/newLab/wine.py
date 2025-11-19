# %%
# Exploring relavant libs
import warnings

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
from sklearn.datasets import load_wine

warnings.filterwarnings("ignore")
print("Doing Imports")


# %%
# Loading and exploring dataset
wine = load_wine()
X, y = wine.data, wine.target
feature_names = wine.feature_names
target_names = wine.target_names

print(f"Dataset : Samples - {X.shape[0]} and Features - {X.shape[1]}")
print(f"Feature names : {feature_names}")
print(f"Target names : {target_names}")

# %%
# Splitting data into Training and Test sets
from sklearn.model_selection import train_test_split

X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=69, stratify=y
)

print(f"Train : {X_train.shape[0]} | Test : {X_test.shape[0]}")

# %%
# Training both Logistic regression and Random forest classifier
from sklearn.ensemble import RandomForestClassifier
from sklearn.linear_model import LogisticRegression

clf_lr = LogisticRegression(max_iter=50)
clf_lr.fit(X_train, y_train)

clf_rf = RandomForestClassifier(n_estimators=10, random_state=69, max_depth=5)
clf_rf.fit(X_train, y_train)

print("Both Models are trained")

# %%
# Evaluate and compare performance of both models using accuracy and f1-scores
from sklearn.metrics import accuracy_score, f1_score
from sklearn.model_selection import cross_val_score

y_pred_lr = clf_lr.predict(X_test)
y_pred_rf = clf_rf.predict(X_test)

acc_lr = accuracy_score(y_test, y_pred_lr)
acc_rf = accuracy_score(y_test, y_pred_rf)

print(f"Logistic regression accuracy : {acc_lr}")
print(f"RandomForestClassifier accuracy : {acc_rf}")

f1_lr = f1_score(y_test, y_pred_lr, average="macro")
f1_rf = f1_score(y_test, y_pred_rf, average="macro")

print(f"Logistic regression f1_score : {f1_lr}")
print(f"RandomForestClassifier f1_score : {f1_rf}")

# %%
# cross-validation scores
cv_lr = cross_val_score(clf_lr, X, y, cv=5)
cv_rf = cross_val_score(clf_rf, X, y, cv=5)

print(f"LogisticRegression CV : {cv_lr.mean()} ±{cv_lr.std()}")
print(f"RandomForestCLassifier CV : {cv_rf.mean()} ±{cv_rf.std()}")

# %%
# Analyse Features for both
coef_abs = np.abs(clf_lr.coef_[0])
lr_importance = pd.DataFrame(
    {"Feature": feature_names, "Importance": coef_abs}
).sort_values("Importance", ascending=False)
# lr_importance.reset_index(drop=True, inplace=True)
# lr_importance.index += 1

print("\nLogistic Regression Coefficients : ")
print(lr_importance)

rf_importance = pd.DataFrame(
    {"Feature": feature_names, "Importance": clf_rf.feature_importances_}
).sort_values("Importance", ascending=False)
# rf_importance.reset_index(drop=True, inplace=True)
# rf_importance.index += 1

print("\nRandom Forest Classifier feature importances : ")
print(rf_importance)

# %%
# Visualise features importance
fig, axes = plt.subplots(1, 2, figsize=(12, 5))

# Plot 1: Logistic Regression
axes[0].barh(lr_importance["Feature"], lr_importance["Importance"], color="steelblue")
axes[0].invert_yaxis()
axes[0].set_xlabel("Absolute Coefficient")
axes[0].set_title("Logistic Regression Feature Importance")
axes[0].grid(axis="x", alpha=0.3)

# Plot 2: Random Forest
axes[1].barh(rf_importance["Feature"], rf_importance["Importance"], color="forestgreen")
axes[1].invert_yaxis()
axes[1].set_xlabel("Importance Score")
axes[1].set_title("Random Forest Feature Importance")
axes[1].grid(axis="x", alpha=0.3)

plt.tight_layout()
plt.savefig("feature_importance.png", dpi=50, bbox_inches="tight")
plt.show()

print("Feature importance plot saved : feature_importance.png")

# %%
# Feature ranking in both methods
lr_rank = lr_importance["Importance"].rank(ascending=False, method="dense").astype(int)
rf_rank = rf_importance["Importance"].rank(ascending=False, method="dense").astype(int)

ranking = pd.DataFrame(
    {"Feature": feature_names, "LR_Rank": lr_rank, "RF_Rank": rf_rank}
)
ranking["Avg_Rank"] = (ranking["LR_Rank"] + ranking["RF_Rank"]) / 2
ranking = ranking.sort_values("Avg_Rank")

print("\nFeature ranking :")
print(ranking[["Feature", "LR_Rank", "RF_Rank", "Avg_Rank"]])

print("Avg ranks calculated based on both models feature importance")

# %%
# Hyperparameter Tuning
from sklearn.model_selection import GridSearchCV, RandomizedSearchCV

param_grid_lr = {
    "penalty": ["l2"],
    "solver": ["lbfgs"],  # best for multiclass
    "C": [0.01, 0.1, 1, 10, 100],  # regularization strength
    "max_iter": [200, 500, 1000],
}

param_grid_rf = {
    "n_estimators": [50, 100, 200],
    "max_depth": [None, 3, 5, 7, 10],
    "min_samples_split": [2, 5, 10],
    "min_samples_leaf": [1, 2, 4],
    "max_features": ["sqrt", "log2", None],
}

lr = LogisticRegression()
grid_lr = GridSearchCV(lr, param_grid_lr, cv=5, scoring="accuracy", n_jobs=-1)

grid_lr.fit(X_train, y_train)

print("Best LR params:", grid_lr.best_params_)
print("Best LR score:", grid_lr.best_score_)

rf = RandomForestClassifier()
grid_rf = GridSearchCV(rf, param_grid_rf, cv=5, scoring="accuracy", n_jobs=-1)

grid_rf.fit(X_train, y_train)

print("Best RF params:", grid_rf.best_params_)
print("Best RF score:", grid_rf.best_score_)


# %%
# After Finetuning, comparing models on test data
best_lr = grid_lr.best_estimator_
best_rf = grid_rf.best_estimator_

acc_lr = best_lr.score(X_test, y_test)
acc_rf = best_rf.score(X_test, y_test)

f1_lr = f1_score(y_test, best_lr.predict(X_test), average="macro")
f1_rf = f1_score(y_test, best_rf.predict(X_test), average="macro")

print("=== Test Performance After Tuning ===")
print(f"Logistic Regression: Accuracy={acc_lr:.4f}, F1={f1_lr:.4f}")
print(f"Random Forest      : Accuracy={acc_rf:.4f}, F1={f1_rf:.4f}\n")


# --- 3. Feature Importance (LR) ---
lr_importance = pd.DataFrame(
    {"Feature": feature_names, "Importance": np.mean(np.abs(best_lr.coef_), axis=0)}
).sort_values("Importance", ascending=False)

# --- 4. Feature Importance (RF) ---
rf_importance = pd.DataFrame(
    {"Feature": feature_names, "Importance": best_rf.feature_importances_}
).sort_values("Importance", ascending=False)


print("=== Top Logistic Regression Features ===")
print(lr_importance.head(5), "\n")

print("=== Top Random Forest Features ===")
print(rf_importance.head(5), "\n")


# --- 5. Merge rankings to compare agreement ---
lr_rank = lr_importance.reset_index(drop=True)
lr_rank.index += 1

rf_rank = rf_importance.reset_index(drop=True)
rf_rank.index += 1

ranking = pd.DataFrame(
    {
        "Feature": feature_names,
        "LR_Rank": [lr_rank[lr_rank["Feature"] == f].index[0] for f in feature_names],
        "RF_Rank": [rf_rank[rf_rank["Feature"] == f].index[0] for f in feature_names],
    }
)

print("=== Combined Feature Ranking (Lower Rank = More Important) ===")
print(ranking.sort_values("LR_Rank").reset_index(drop=True))
print()
print(ranking.sort_values("RF_Rank").reset_index(drop=True))

# %%
if acc_lr > acc_rf:
    print(
        "Based on accuracy LogisticRegression performs better than RandomForestClassifier"
    )
elif acc_rf > acc_lr:
    print(
        "Based on accuracy RandomForestClassifier performs better than LogisticRegression"
    )
else:
    print("Both Models perform equally well")
