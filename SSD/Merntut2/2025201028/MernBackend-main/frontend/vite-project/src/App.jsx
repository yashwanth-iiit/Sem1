import { useState, useEffect } from "react";
import axios from "axios";
import "./App.css";

function App() {
  const [notes, setNotes] = useState([]);
  const [newNote, setNewNote] = useState({ title: "", content: "" });
  const [selectedNote, setSelectedNote] = useState(null);

  useEffect(() => {
    fetchNotes();
  }, []);

  const fetchNotes = async () => {
    try {
      const response = await axios.get("http://localhost:5001/api/notes");
      setNotes(response.data);
    } catch (error) {
      console.error("Error fetching notes:", error);
    }
  };

  const handleInputChange = (e) => {
    const { name, value } = e.target;
    setNewNote({ ...newNote, [name]: value });
  };

  const handleEditInputChange = (e) => {
    const { name, value } = e.target;
    setSelectedNote({ ...selectedNote, [name]: value });
  };

  const handleAddNote = async (e) => {
    e.preventDefault();
    try {
      await axios.post("http://localhost:5001/api/notes", newNote);
      setNewNote({ title: "", content: "" });
      fetchNotes();
    } catch (error) {
      console.error("Error adding note:", error);
    }
  };

  const handleDeleteNote = async (id) => {
    try {
      await axios.delete(`http://localhost:5001/api/notes/${id}`);
      fetchNotes();
    } catch (error) {
      console.error("Error deleting note:", error);
    }
  };

  const selectNote = (note) => {
    setSelectedNote(note);
  };

  const handleUpdateNote = async (e) => {
    e.preventDefault();
    try {
      await axios.put(`http://localhost:5001/api/notes/${selectedNote._id}`, selectedNote);
      setSelectedNote(null);
      fetchNotes();
    } catch (error) {
      console.error("Error updating note:", error);
    }
  };

  return (
    <div className="App">
      <h1>Todo App</h1>
      <form onSubmit={handleAddNote}>
        <input
          type="text"
          name="title"
          placeholder="Title"
          value={newNote.title}
          onChange={handleInputChange}
          required
        />
        <textarea
          name="content"
          placeholder="Content"
          value={newNote.content}
          onChange={handleInputChange}
          required
        ></textarea>
        <button type="submit">Add Note</button>
      </form>

      <div className="notes-list">
        {notes.map((note) => (
          <div key={note._id} className="note-card">
            <h3>{note.title}</h3>
            <p>{note.content}</p>
            <div className="card-buttons">
              <button onClick={() => selectNote(note)}>Edit</button>
              <button onClick={() => handleDeleteNote(note._id)}>Delete</button>
            </div>
          </div>
        ))}
      </div>

      {selectedNote && (
        <div className="edit-note">
          <h2>Edit Note</h2>
          <form onSubmit={handleUpdateNote}>
            <input
              type="text"
              name="title"
              value={selectedNote.title}
              onChange={handleEditInputChange}
            />
            <textarea
              name="content"
              value={selectedNote.content}
              onChange={handleEditInputChange}
            ></textarea>
            <button type="submit">Update Note</button>
            <button type="button" onClick={() => setSelectedNote(null)}>
              Cancel
            </button>
          </form>
        </div>
      )}
    </div>
  );
}

export default App;