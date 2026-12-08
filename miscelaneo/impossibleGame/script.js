class Game15 {
    constructor() {
        this.board = [];
        this.boardSize = 4; // Tamaño por defecto
        this.emptyPosition = { row: 3, col: 3 };
        this.moves = 0;
        this.seconds = 0;
        this.timer = null;
        this.gameStarted = false;
        this.playerName = '';
        
        this.initializeGame();
    }

    initializeGame() {
        this.requestBoardSize();
        this.setupEventListeners();
        this.requestPlayerName();
    }

    requestBoardSize() {
        let size;
        do {
            size = prompt('¡Bienvenido al Juego de Fichas!\n\nPor favor, ingresa el número de casillas por lado del tablero (mínimo 3):');
            if (size === null) {
                size = 4; // Valor por defecto si cancela
                break;
            }
            size = parseInt(size);
        } while (isNaN(size) || size < 3);
        
        this.boardSize = size;
        this.emptyPosition = { row: size - 1, col: size - 1 };
        this.createBoard();
    }

    requestPlayerName() {
        this.playerName = prompt('¡Bienvenido al Juego de Fichas!\n\nPor favor, ingresa tu nombre:');
        
        if (!this.playerName || this.playerName.trim() === '') {
            this.playerName = 'Jugador';
        }
        
        document.getElementById('player-name').textContent = this.playerName;
    }

    createBoard() {
        const gameBoard = document.getElementById('game-board');
        gameBoard.innerHTML = '';
        
        // Configurar el grid dinámicamente
        gameBoard.style.gridTemplateColumns = `repeat(${this.boardSize}, 1fr)`;
        gameBoard.style.gridTemplateRows = `repeat(${this.boardSize}, 1fr)`;
        gameBoard.style.width = `${this.boardSize * 100}px`;
        gameBoard.style.height = `${this.boardSize * 100}px`;
        
        // Crear el tablero con números del 1 al (boardSize² - 1) y un espacio vacío
        this.board = [];
        const totalTiles = this.boardSize * this.boardSize;
        
        for (let i = 0; i < this.boardSize; i++) {
            this.board[i] = [];
            for (let j = 0; j < this.boardSize; j++) {
                const tile = document.createElement('div');
                tile.className = 'tile';
                
                const position = i * this.boardSize + j;
                if (position < totalTiles - 1) {
                    tile.textContent = position + 1;
                    tile.dataset.value = position + 1;
                } else {
                    tile.className += ' empty';
                    tile.dataset.value = '0';
                }
                
                tile.dataset.row = i;
                tile.dataset.col = j;
                tile.addEventListener('click', () => this.handleTileClick(i, j));
                
                gameBoard.appendChild(tile);
                this.board[i][j] = position < totalTiles - 1 ? position + 1 : 0;
            }
        }
        
        this.emptyPosition = { row: this.boardSize - 1, col: this.boardSize - 1 };
        this.updateMovableTiles();
    }

    setupEventListeners() {
        document.getElementById('new-game-btn').addEventListener('click', () => this.newGame());
        document.getElementById('shuffle-btn').addEventListener('click', () => this.shuffleBoard());
    }

    shuffleBoard() {
        if (this.gameStarted) {
            return;
        }
        
        // Crear array de números dinámicamente
        const totalTiles = this.boardSize * this.boardSize;
        const numbers = [];
        for (let i = 1; i < totalTiles; i++) {
            numbers.push(i);
        }
        numbers.push(0); // Agregar el espacio vacío al final
        
        // Algoritmo de Fisher-Yates para mezclar
        for (let i = numbers.length - 1; i > 0; i--) {
            const j = Math.floor(Math.random() * (i + 1));
            [numbers[i], numbers[j]] = [numbers[j], numbers[i]];
        }
        
        // Verificar que el tablero sea solucionable
        while (!this.isSolvable(numbers)) {
            for (let i = numbers.length - 1; i > 0; i--) {
                const j = Math.floor(Math.random() * (i + 1));
                [numbers[i], numbers[j]] = [numbers[j], numbers[i]];
            }
        }
        
        // Actualizar el tablero
        let index = 0;
        for (let i = 0; i < this.boardSize; i++) {
            for (let j = 0; j < this.boardSize; j++) {
                this.board[i][j] = numbers[index];
                const tile = document.querySelector(`[data-row="${i}"][data-col="${j}"]`);
                
                if (numbers[index] === 0) {
                    tile.className = 'tile empty';
                    tile.textContent = '';
                    tile.dataset.value = '0';
                    this.emptyPosition = { row: i, col: j };
                } else {
                    tile.className = 'tile';
                    tile.textContent = numbers[index];
                    tile.dataset.value = numbers[index];
                }
                
                index++;
            }
        }
        
        this.updateMovableTiles();
    }

    isSolvable(numbers) {
        // Contar inversiones (pares donde un número mayor precede a uno menor)
        let inversions = 0;
        for (let i = 0; i < numbers.length - 1; i++) {
            if (numbers[i] !== 0) {
                for (let j = i + 1; j < numbers.length; j++) {
                    if (numbers[j] !== 0 && numbers[i] > numbers[j]) {
                        inversions++;
                    }
                }
            }
        }
        
        // Encontrar la fila del espacio vacío (contando desde abajo)
        const emptyIndex = numbers.indexOf(0);
        const emptyRow = Math.floor(emptyIndex / this.boardSize);
        const emptyRowFromBottom = this.boardSize - emptyRow;
        
        // El tablero es solucionable si:
        // - El número de inversiones es par y el espacio vacío está en una fila impar desde abajo, O
        // - El número de inversiones es impar y el espacio vacío está en una fila par desde abajo
        return (inversions % 2 === 0) === (emptyRowFromBottom % 2 === 1);
    }

    handleTileClick(row, col) {
        if (!this.gameStarted) {
            this.startGame();
        }
        
        if (this.canMove(row, col)) {
            this.moveTile(row, col);
            this.moves++;
            document.getElementById('moves').textContent = this.moves;
            
            if (this.checkWin()) {
                this.endGame();
            }
        }
    }

    canMove(row, col) {
        const rowDiff = Math.abs(row - this.emptyPosition.row);
        const colDiff = Math.abs(col - this.emptyPosition.col);
        
        // Solo se puede mover si está adyacente al espacio vacío
        return (rowDiff === 1 && colDiff === 0) || (rowDiff === 0 && colDiff === 1);
    }

    moveTile(row, col) {
        // Intercambiar la ficha con el espacio vacío
        const temp = this.board[row][col];
        this.board[row][col] = 0;
        this.board[this.emptyPosition.row][this.emptyPosition.col] = temp;
        
        // Actualizar la interfaz
        const clickedTile = document.querySelector(`[data-row="${row}"][data-col="${col}"]`);
        const emptyTile = document.querySelector(`[data-row="${this.emptyPosition.row}"][data-col="${this.emptyPosition.col}"]`);
        
        // Intercambiar contenido
        emptyTile.textContent = clickedTile.textContent;
        emptyTile.dataset.value = clickedTile.dataset.value;
        emptyTile.className = 'tile';
        
        clickedTile.textContent = '';
        clickedTile.dataset.value = '0';
        clickedTile.className = 'tile empty';
        
        // Actualizar posición del espacio vacío
        this.emptyPosition = { row: row, col: col };
        
        this.updateMovableTiles();
    }

    updateMovableTiles() {
        // Remover todas las clases de fichas movibles
        document.querySelectorAll('.tile').forEach(tile => {
            tile.classList.remove('movable');
        });
        
        // Agregar clase a fichas que se pueden mover
        for (let i = 0; i < this.boardSize; i++) {
            for (let j = 0; j < this.boardSize; j++) {
                if (this.canMove(i, j)) {
                    const tile = document.querySelector(`[data-row="${i}"][data-col="${j}"]`);
                    tile.classList.add('movable');
                }
            }
        }
    }

    startGame() {
        if (!this.gameStarted) {
            this.gameStarted = true;
            this.seconds = 0;
            this.moves = 0;
            document.getElementById('moves').textContent = '0';
            
            this.timer = setInterval(() => {
                this.seconds++;
                const minutes = Math.floor(this.seconds / 60);
                const remainingSeconds = this.seconds % 60;
                document.getElementById('timer').textContent = 
                    `${minutes.toString().padStart(2, '0')}:${remainingSeconds.toString().padStart(2, '0')}`;
            }, 1000);
        }
    }

    checkWin() {
        // Verificar si las fichas están en orden ascendente (victoria tradicional)
        const traditionalWin = this.checkTraditionalWin();
        
        // Verificar si las fichas están en forma de espiral (nueva victoria)
        const spiralWin = this.checkSpiralWin();
        
        return traditionalWin || spiralWin;
    }

    checkTraditionalWin() {
        // Verificar si las fichas están en orden ascendente
        for (let i = 0; i < this.boardSize; i++) {
            for (let j = 0; j < this.boardSize; j++) {
                const expectedValue = i * this.boardSize + j + 1;
                if (i === this.boardSize - 1 && j === this.boardSize - 1) {
                    // La última posición debe estar vacía
                    if (this.board[i][j] !== 0) {
                        return false;
                    }
                } else {
                    // Las demás posiciones deben tener el número correcto
                    if (this.board[i][j] !== expectedValue) {
                        return false;
                    }
                }
            }
        }
        return true;
    }

    checkSpiralWin() {
        // Generar el patrón de espiral esperado
        const spiralPattern = this.generateSpiralPattern();
        
        // Comparar el tablero actual con el patrón de espiral
        for (let i = 0; i < this.boardSize; i++) {
            for (let j = 0; j < this.boardSize; j++) {
                if (this.board[i][j] !== spiralPattern[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }

    generateSpiralPattern() {
        const pattern = [];
        for (let i = 0; i < this.boardSize; i++) {
            pattern[i] = [];
            for (let j = 0; j < this.boardSize; j++) {
                pattern[i][j] = 0;
            }
        }
        
        let currentNumber = 1;
        let top = 0, bottom = this.boardSize - 1, left = 0, right = this.boardSize - 1;
        
        while (top <= bottom && left <= right) {
            // Mover de izquierda a derecha en la fila superior
            for (let i = left; i <= right; i++) {
                pattern[top][i] = currentNumber++;
            }
            top++;
            
            // Mover de arriba a abajo en la columna derecha
            for (let i = top; i <= bottom; i++) {
                pattern[i][right] = currentNumber++;
            }
            right--;
            
            // Mover de derecha a izquierda en la fila inferior
            if (top <= bottom) {
                for (let i = right; i >= left; i--) {
                    pattern[bottom][i] = currentNumber++;
                }
                bottom--;
            }
            
            // Mover de abajo a arriba en la columna izquierda
            if (left <= right) {
                for (let i = bottom; i >= top; i--) {
                    pattern[i][left] = currentNumber++;
                }
                left++;
            }
        }
        
        // La última posición debe estar vacía (0)
        pattern[this.boardSize - 1][this.boardSize - 1] = 0;
        
        return pattern;
    }

    endGame() {
        clearInterval(this.timer);
        this.gameStarted = false;
        
        const minutes = Math.floor(this.seconds / 60);
        const remainingSeconds = this.seconds % 60;
        const timeString = `${minutes.toString().padStart(2, '0')}:${remainingSeconds.toString().padStart(2, '0')}`;
        
        alert(`¡Felicidades ${this.playerName}!\n\n¡Ganaste en ${timeString} con ${this.moves} movimientos!`);
    }

    newGame() {
        clearInterval(this.timer);
        this.gameStarted = false;
        this.moves = 0;
        this.seconds = 0;
        document.getElementById('moves').textContent = '0';
        document.getElementById('timer').textContent = '00:00';
        
        this.requestBoardSize();
        this.shuffleBoard();
    }
}

// Inicializar el juego cuando se carga la página
document.addEventListener('DOMContentLoaded', () => {
    new Game15();
});
