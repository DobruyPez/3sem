class TodoList {
    constructor() {
      this.tasks = [];
      this.filteredTasks = [];
      this.filter = 'all'; // all, completed, notCompleted
      this.init();
    }
  
    init() {
      this.taskInput = document.getElementById('taskInput');
      this.addTaskBtn = document.getElementById('addTaskBtn');
      this.taskList = document.getElementById('taskList');
  
      this.addTaskBtn.addEventListener('click', () => this.addTask());
      document.getElementById('showAll').addEventListener('click', () => this.setFilter('all'));
      document.getElementById('showCompleted').addEventListener('click', () => this.setFilter('completed'));
      document.getElementById('showNotCompleted').addEventListener('click', () => this.setFilter('notCompleted'));
    }
  
    addTask() {
      const taskName = this.taskInput.value.trim();
      if (taskName) {
        this.tasks.push({ id: Date.now(), name: taskName, completed: false });
        this.taskInput.value = '';
        this.updateTasks();
      }
    }
  
    toggleTask(id) {
      const task = this.tasks.find(task => task.id === id);
      if (task) {
        task.completed = !task.completed;
        this.updateTasks();
      }
    }
  
    deleteTask(id) {
      this.tasks = this.tasks.filter(task => task.id !== id);
      this.updateTasks();
    }
  
    editTask(id) {
      const task = this.tasks.find(task => task.id === id);
      if (task) {
        const newName = prompt('Редактировать задачу:', task.name);
        if (newName) {
          task.name = newName;
          this.updateTasks();
        }
      }
    }
  
    setFilter(filter) {
      this.filter = filter;
      this.updateTasks();
    }
  
    updateTasks() {
      this.filteredTasks = this.tasks.filter(task => {
        if (this.filter === 'completed') return task.completed;
        if (this.filter === 'notCompleted') return !task.completed;
        return true;
      });
  
      this.renderTasks();
    }
  
    renderTasks() {
        this.taskList.innerHTML = '';
        this.filteredTasks.forEach(task => {
          const li = document.createElement('li');
          li.className = 'task';
      
          const checkbox = document.createElement('input');
          checkbox.type = 'checkbox';
          checkbox.checked = task.completed;
          checkbox.addEventListener('change', () => this.toggleTask(task.id));
      
          const label = document.createElement('label');
          label.textContent = task.name;
      
          const deleteBtn = document.createElement('button');
          deleteBtn.textContent = 'Удалить';
          deleteBtn.className = 'dellBtn'; 
          deleteBtn.addEventListener('click', () => this.deleteTask(task.id));
      
          const editBtn = document.createElement('button');
          editBtn.textContent = 'Редактировать';
          editBtn.className = 'changeBtn'; 
          editBtn.addEventListener('click', () => this.editTask(task.id));
      
          li.appendChild(checkbox);
          li.appendChild(label);
          li.appendChild(editBtn);
          li.appendChild(deleteBtn);
      
          this.taskList.appendChild(li);
        });
      }
      
  }
  
  new TodoList();
  