class Grid {
    constructor(n = 3, mix, remove) {
        this.n = n;
        this.table = Array.from({ length: n * n }, (_, i) =>
            Array.from({ length: n * n }, (_, j) =>
                ((i * n + Math.floor(i / n) + j) % (n * n)) + 1
            )
        );        
        this.mix(mix);
        this.defaultTable = this.table.map(row => [...row]);
        this.removeRandomElements(remove);
    }

    show1() {
        this.table.forEach(row => console.log(row));
    }
    
    show2() {
        this.defaultTable.forEach(row => console.log(row));
    }

    renderToPageParent() {
        document.documentElement.style.setProperty('--n', this.n);

        const existingContainer = document.querySelector(".matrix-container");
        if (existingContainer) {
            existingContainer.remove();
        }
    
        const container = document.createElement("div");
        container.classList.add("matrix-container"); 
        container.style.display = "grid";
        container.style.gridTemplateRows = `repeat(${this.n * this.n}, 1fr)`;
        container.style.gridTemplateColumns = `repeat(${this.n * this.n}, 1fr)`;
        container.style.gap = "0px";
        container.style.margin = "20px";
        container.style.border = "5px solid black";
        container.style.width = `${this.n * this.n * 40}px`;
        container.style.height = `${this.n * this.n * 40}px`;
    
        this.table.forEach((row, rowIndex) => {
            row.forEach((value, colIndex) => {
                const cell = document.createElement("div");
                cell.style.display = "flex";
                cell.style.alignItems = "center";
                cell.style.justifyContent = "center";
                cell.style.fontSize = "20px";
                cell.style.backgroundColor = "#f3f3f3";
                cell.style.boxSizing = "border-box"; 
    
                cell.style.borderTop = "1px solid black";
                cell.style.borderLeft = "1px solid black";
    
                if (rowIndex === this.n * this.n - 1) {
                    cell.style.borderBottom = "1px solid black";
                } else if (rowIndex === this.n * this.n - 1 || (rowIndex + 1) % this.n === 0) {
                    cell.style.borderBottom = "5px solid black";
                } else {
                    cell.style.borderBottom = "1px solid black";
                }

                cell.dataset.row = rowIndex.toString();
                cell.dataset.col = colIndex.toString();
    
                if (colIndex === this.n * this.n - 1) {
                    cell.style.borderRight = "2px solid black";
                } else if (colIndex === this.n * this.n - 1 || (colIndex + 1) % this.n === 0) {
                    cell.style.borderRight = "5px solid black";
                } else {
                    cell.style.borderRight = "1px solid black";
                }
    
                if (value !== 0) {
                    cell.textContent = value;
                }
    
                cell.addEventListener("click", () => {
                    this.handleCellClick(rowIndex, colIndex, cell, value);
                });
    
                container.appendChild(cell);
            });
        });
    
        document.body.appendChild(container);
    }    
    
    handleCellClickParent(rowIndex, colIndex, cell, value) {
        if (value > 0) {
            return 0; 
        }

        let flag = 0;
        const inputField = document.createElement("input");
        inputField.type = "text";
        inputField.value = this.table[rowIndex][colIndex] !== 0 ? this.table[rowIndex][colIndex] : '';
        inputField.style.fontSize = "20px";
        inputField.style.textAlign = "center";
        inputField.style.width = "90%";
        inputField.style.height = "90%";
        
        cell.innerHTML = ''; 
        cell.appendChild(inputField);
        
        inputField.focus();
        
        inputField.addEventListener("blur", () => {
            const newValue = inputField.value.trim();
    
            if (newValue !== '' && /^[1-9]$/.test(newValue)) {
                this.table[rowIndex][colIndex] = parseInt(newValue);
                flag = 0;
            } else if (newValue === '') {
                flag = 1;
            } else {
                this.table[rowIndex][colIndex] = '';
            }               

            const hasRepeats = this.checkAndColorRepeats();
            // console.log("hasRepeats " + hasRepeats);
            
            if (hasRepeats) {
                this.table[rowIndex][colIndex] = 0;
                flag = 1;
            }
                  
            console.log (flag);          
            this.renderToPage();
            return flag;
        });   
        return flag;
    }    

    checkAndColorRepeats() {
        let hasRepeats = false;
    
        for (let i = 0; i < this.n * this.n; i++) {
            for (let j = 0; j < this.n * this.n; j++) {
                const cellValue = this.table[i][j];
                const defaultValue = this.defaultTable[i][j];
    
                if (cellValue !== defaultValue && cellValue !== 0) {
                    hasRepeats = true;
    
                    const cellElement = document.querySelectorAll('.matrix-container div')[(i * this.n * this.n) + j];
    
                    if (cellElement) {
                        cellElement.style.backgroundColor = 'red';
                    } else {
                        console.error(`Не удалось найти элемент для ячейки с индексом [${i}, ${j}]`);
                    }
                }
            }
        }
        return hasRepeats;
    }
    

    transposing() {
        this.table = this.table[0].map((_, colIndex) =>
            this.table.map(row => row[colIndex])
        );
    }

    swapRowsSmall() {
        const area = Math.floor(Math.random() * this.n); 
        const line1 = Math.floor(Math.random() * this.n);
        let line2;

        do {
            line2 = Math.floor(Math.random() * this.n); 
        } while (line1 === line2);

        const N1 = area * this.n + line1;
        const N2 = area * this.n + line2;

        [this.table[N1], this.table[N2]] = [this.table[N2], this.table[N1]];
    }

    swapColumnsSmall() {
        this.transposing();
        this.swapRowsSmall();
        this.transposing();
    }

    swapRowsArea() {
        const area1 = Math.floor(Math.random() * this.n); 
        let area2;

        do {
            area2 = Math.floor(Math.random() * this.n); 
        } while (area1 === area2);

        for (let i = 0; i < this.n; i++) {
            const N1 = area1 * this.n + i;
            const N2 = area2 * this.n + i;

            [this.table[N1], this.table[N2]] = [this.table[N2], this.table[N1]];
        }
    }

    swapColumnsArea() {
        this.transposing();
        this.swapRowsArea();
        this.transposing();
    }

    mix(amt = 10) {
        const mixFunctions = [
            () => this.transposing(),
            () => this.swapRowsSmall(),
            () => this.swapColumnsSmall(),
            () => this.swapRowsArea(),
            () => this.swapColumnsArea(),
        ];

        for (let i = 0; i < amt; i++) {
            const idFunc = Math.floor(Math.random() * mixFunctions.length);
            mixFunctions[idFunc]();
        }        
        this.defaultTable = this.table.map(row => [...row]);
    }

    copyGrid(targetGrid) {
        targetGrid.table = this.table.map(row => [...row]);
        targetGrid.defaultTable = this.defaultTable.map(row => [...row]);
    }

    removeRandomElements(num) {
        const totalCells = this.n * this.n * this.n * this.n;
        if (num > totalCells) {
            num = totalCells;
        }

        let iterator = 0;
        const flook = Array.from({ length: this.n * this.n }, () => Array(this.n * this.n).fill(0)); 

        while (iterator < num) { 
            const i = Math.floor(Math.random() * this.n * this.n);
            const j = Math.floor(Math.random() * this.n * this.n);

            if (flook[i][j] === 0) {
                iterator++;
                flook[i][j] = 1; 

                this.table[i][j] = 0; 
            }
        }
    }
}

class GridWithGame extends Grid {
    constructor(n = 3, mix, remove, attempts = 10) {
        super(n, mix, remove); 
        this.moves = remove + attempts;
        this.movesDefault = this.moves;
        this.mix = mix;
        this.remove = remove;

        this.movesDisplay = document.createElement("h1"); 
        this.movesDisplay.classList.add("moves-display");
        this.updateMovesDisplay(); 
        document.body.appendChild(this.movesDisplay); 

        this.reloadButton = document.createElement("button");
        this.reloadButton.classList.add("reload-button");
        this.reloadButton.textContent = "Try Again";
        this.reloadButton.addEventListener("click", () => this.renderToPage(true)); 
        document.body.appendChild(this.reloadButton);

        this.reloadGameDisplay();
    }

    updateMovesDisplay() {
        this.movesDisplay.textContent = `Moves Remaining: ${this.moves}`; 
    }

    reloadGameDisplay() {
        this.reloadButton.style.position = "fixed";
        this.reloadButton.style.top = "60px"; 
        this.reloadButton.style.right = "10px";
        this.reloadButton.style.fontSize = "20px";
        this.reloadButton.style.padding = "10px 20px";
        this.reloadButton.style.borderRadius = "8px";
        this.reloadButton.style.cursor = "pointer";
    }

    reloadGame() {        
        console.log(`mix = ${this.mix} remove = ${this.remove}`);
        this.table = Array.from({ length: this.n * this.n }, (_, i) =>
            Array.from({ length: this.n * this.n }, (_, j) =>
                ((i * this.n + Math.floor(i / this.n) + j) % (this.n * this.n)) + 1
            )
        );      
        // console.log(`table`);
        // this.show1();  
        // console.log(`defaultable`);
        // this.show2();
        this.defaultTable = this.table.map(row => [...row]);
        // console.log(`defaultable`);
        // this.show2();
        this.mixElements(this.mix); 
        // console.log(`table`);
        // this.show1();
        this.removeRandomElements(this.remove); 
        // console.log(`table`);
        // this.show1();
        // console.log(`defaultable`);
        // this.show2();
        this.moves = this.movesDefault; 
        // this.renderToPage(false); 
       this.renderToPage(false); 
    }

    renderToPage(needToReload = false) {
        if (needToReload) {
            this.reloadGame();
        }
        if (this.checkPuzzleSolved()) {
            this.showWin();
        }
        this.updateMovesDisplay();

        // const cellClickListener = (e) => {
        //     const cell = e.target;
        
        //     // Проверяем, является ли элемент ячейкой таблицы
        //     if (!cell || !cell.closest(".matrix-container > div")) return;
        
        //     // Получаем координаты и значение
        //     const rowIndex = parseInt(cell.dataset.row, 10);
        //     const colIndex = parseInt(cell.dataset.col, 10);
        //     const value = parseInt(cell.textContent, 10) || 0;
        
        //     console.log("Клик по ячейке:", { rowIndex, colIndex, value });
        
        //     // Вызываем метод обработки клика
        //     this.handleCellClick(rowIndex, colIndex, cell, value);
        // };
        
        // // Привязываем обработчик на контейнер таблицы
        // document.body.addEventListener("click", (e) => {
        //     if (e.target.closest(".matrix-container")) {
        //         cellClickListener(e);
        //     }
        // });

        this.renderToPageParent();
    }

    handleCellClick(rowIndex, colIndex, cell, value) {
        if (value == 0 ) {
            this.moves--;
        }

        let flag = true;   

        if (this.moves <= 0) return this.showLos();

        console.log(`Moves remaining: ${this.moves}`);
        
        let numMoves = this.handleCellClickParent(rowIndex, colIndex, cell, value);
        if (this.checkAndColorRepeats()) {
            console.log("repetes" + this.checkAndColorRepeats());
            this.numMoves--;
        }
        console.log(value);
        console.log(numMoves);
        // this.renderToPage(false);
        // if (value == 0 ) {
        //     this.moves++;
        // }
        // console.log(numMoves);
        // this.moves += numMoves; //this.handleCellClickParent(rowIndex, colIndex, cell, value);
        return flag;
    }

    showLos() {
        const popup = document.createElement("div");
        popup.classList.add("popup", "lose");  
        
        const message = document.createElement("h2");
        message.textContent = "You Lose";
        popup.appendChild(message);
    
        const tryAgain = document.createElement("button");
        tryAgain.textContent = "Try Again";
        tryAgain.style.cursor = "pointer";
        
        tryAgain.addEventListener("click", () => {
            this.reloadGame();
            document.body.removeChild(popup); 
        });
    
        popup.appendChild(tryAgain);
        document.body.appendChild(popup);
    }

    checkPuzzleSolved() {
        for (let i = 0; i < this.n * this.n; i++) {
            for (let j = 0; j < this.n * this.n; j++) {
                if (this.table[i][j] !== this.defaultTable[i][j]) {
                    return false;
                }
            }
        }
        return true; 
    }

    showWin() {
        const popup = document.createElement("div");
        popup.classList.add("popup", "win");  
        
        const message = document.createElement("h2");
        message.textContent = "You Win!";
        popup.appendChild(message);
    
        const playAgain = document.createElement("button");
        playAgain.textContent = "Play Again";
        playAgain.style.cursor = "pointer";
    
        playAgain.addEventListener("click", () => {
            this.reloadGame();
            document.body.removeChild(popup); 
        });
    
        popup.appendChild(playAgain);
        document.body.appendChild(popup);
    }

    mixElements(amt = 10) {
        super.mix(amt); 
        this.moves = this.movesDefault;
    }
}

const grid1 = new GridWithGame(3, 30, 1, 5);
grid1.renderToPage()
