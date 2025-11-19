const taskform = document.getElementById('task-form');
const taskInput = document.getElementById('task-input');
const taskList = document.getElementById('task-list');

taskform.addEventListener('submit', function(event){
    event.preventDefault();

    const taskText = taskInput.value.trim();
    if(taskInput != ''){
        const listItem = document.createElement('li');
        listItem.classList.add('task-item');
        listItem.textContent = taskText;
        listItem.setAttribute('draggable', 'true');

        const removeButton = document.createElement('button');
        removeButton.textContent = 'Remove';
        removeButton.classList.add('remove-button');
        
        listItem.appendChild(removeButton);
        taskList.appendChild(listItem);

        taskInput.value = '';
    }
});

taskList.addEventListener('click', function(event){
    event.preventDefault();

    if(event.target.classList.contains('remove-button')){
        const listItem = event.target.parentElement;
        taskList.removeChild(listItem);
    }
});

taskList.addEventListener('dragstart', function(event){
    if(event.target.classList.contains('task-item')){
        event.target.classList.add('dragging');
    }
});

taskList.addEventListener('dragend', function(event){
    if(event.target.classList.contains('task-item')){
        event.target.classList.remove('dragging');
    }
});

taskList.addEventListener('dragover', function(event){
    event.preventDefault();

    const draggingItem = document.querySelector('.dragging');
    const afterElement = getDragAfterElement(taskList, event.clientY);

    if(afterElement == null){
        taskList.appendChild(draggingItem);
    } else {
        taskList.insertBefore(draggingItem, afterElement);
    }
});

function getDragAfterElement(container, y){
    const draggableElements = [...container.querySelectorAll('.task-item:not(.dragging)')];

    return draggableElements.reduce((closest, child) => {
        const box = child.getBoundingClientRect();
        const offset = y - box.top - box.height / 2;

        if(offset < 0 && offset > closest.offset){
            return {offset: offset, element: child};
        } else {
            return closest;
        }
    }, {offset: Number.NEGATIVE_INFINITY}).element; 
}

taskList.addEventListener('drop', function(event){
    event.preventDefault();
});
