//1
let numbers = [1, 2, 3];
let [y, x, t] = numbers; // Destructuring the first element
console.log(y); // Outputs: 1
//2
let user = { name: 'John', age: 30 };
let admin = { admin: true, ...user };
console.log(admin); // Outputs: { admin: true, name: 'John', age: 30 }
//3
let store = {
    state: {
      profilePage: {
        posts: [
          {id: 1, message: 'Hi', likesCount: 12},
          {id: 2, message: 'By', likesCount: 1}
        ],
        newPostText: 'About me'
      },
      dialogsPage: {
        dialogs: [
          {id: 1, name: 'Valera'},
          {id: 2, name: 'Andrey'},
          {id: 3, name: 'Sasha'},
          {id: 4, name: 'Viktor'}
        ],
        messages: [
          {id: 1, message: 'hi'},
          {id: 2, message: 'hi hi'},
          {id: 3, message: 'hi hi hi'}
        ]
      },
      sidebar: []
    }
  };
  
  // Destructuring up to the third level
  const { state: { profilePage: { posts }, dialogsPage: { dialogs, messages } } } = store;
  
  // Extracting likesCount values
  posts.forEach(post => console.log(post.likesCount)); // Outputs: 12, 1
  
  // Filtering users with even ids
  let evenDialogs = dialogs.filter(dialog => dialog.id % 2 === 0);
  console.log(evenDialogs); // Outputs dialogs with id: 2, 4
  
  // Replacing messages with 'Hello user'
  let updatedMessages = messages.map(msg => ({ ...msg, message: 'Hello user' }));
  console.log(updatedMessages); 
  //4
  let tasks = [
    { id: 1, title: 'HTML&CSS', isDone: true },
    { id: 2, title: 'JS', isDone: true },
    { id: 3, title: 'ReactJS', isDone: false },
    { id: 4, title: 'Rest API', isDone: false },
    { id: 5, title: 'GraphQL', isDone: false }
  ];
  
  let newTask = { id: 6, title: 'NodeJS', isDone: false };
  tasks = [...tasks, newTask];
  console.log(tasks); 
  //5
  function sumValues(x, y, z) {
    return x + y + z;
  }
  
  let arr = [1, 2, 3, 6, 8];
  console.log("6"); // Outputs: 6
  console.log(sumValues(...arr)); // Outputs: 6
  
  
  