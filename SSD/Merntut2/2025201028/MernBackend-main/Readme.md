# MERN Lab 2 - Notes/TodoList Application

This is a full-stack MERN (MongoDB, Express, React, Node.js) application for a simple Notes/TodoList app.

## Features

  * **RESTful API** for creating, reading, updating, and deleting notes.
  * **MongoDB** database with **Mongoose** for data modeling.
  * **React** frontend for a dynamic user experience.
  * **Jest & Supertest** for API testing.

## Getting Started

### Prerequisites

  * [Node.js](https://nodejs.org/)
  * [React](https://react.dev/)
  * [MongoDB](https://www.mongodb.com/try/download/community)
  * [ExpressJS](https://expressjs.com/)
  * [Bruno](https://www.usebruno.com/)

### Installation

1.  **Clone the repository:**

    ```bash
    git clone https://github.com/yashwanth-iiit/MernBackend.git
    cd MernBackend
    ```

2.  **Install backend dependencies:**

    ```bash
    cd backend
    npm install
    ```

3.  **Install frontend dependencies:**

    ```bash
    cd ../frontend/vite-project
    npm install
    ```

4.  **Set up environment variables : ( a '.env' file exists in backend dir to run mongo locally, so can skip this)**

    Create a `.env` file in the `backend` directory with the following content:

    ```
    MONGO_URI=mongodb://localhost:27017/todoList
    ```

5.  **Start MongoDB** (if not already running):

    ```bash
    sudo systemctl start mongod
    # or
    mongod
    ```

### Running the Application

1.  **Start the backend server:**

    ```bash
    cd backend
    npm run dev
    ```

    The backend server will run on `http://localhost:5001`.

2.  **Start the frontend server:**

    ```bash
    cd frontend/vite-project
    npm run dev
    ```

    The frontend will be available at `http://localhost:5173`.

### API Endpoints

| Method | Endpoint | Description | Body (JSON) Example |
| :--- | :--- | :--- | :--- |
| `GET` | `/api/notes` | Get all notes/todos | |
| `POST` | `/api/notes` | Create a new note/todo | `{ "title": "Test", "content": "Hello" }` |
| `PUT` | `/api/notes/:id` | Update a note/todo | `{ "title": "Updated", "content": "Updated" }` |
| `DELETE` | `/api/notes/:id` | Delete a note/todo | |

### Running Tests

To run tests with a separate test database:

```bash
cd backend
MONGO_URI="mongodb://localhost:27017/todoList_test" npx jest
```

-----

## Project Structure

```
MernBackend/
├── backend/
│   ├── src/
│   │   ├── config/
│   │   │   └── db.js
│   │   ├── controller/
│   │   │   └── notesController.js
│   │   ├── models/
│   │   │   └── Note.js
│   │   ├── routes/
│   │   │   └── notesRouter.js
│   │   └── server.js
│   ├── tests/
│   │   └── notes.test.js
│   ├── .env
│   ├── package.json
│   └── Readme.md
└── frontend/
    └── vite-project/
        ├── public/
        ├── src/
        ├── .gitignore
        ├── index.html
        ├── package.json
        └── vite.config.js
```

-----
