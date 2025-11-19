class JigsawPuzzle {
    constructor() {
        this.currentImage = null;
        this.difficulty = null;
        this.grid = { rows: 0, cols: 0 };
        this.pieces = [];
        this.placedPieces = 0;
        this.totalPieces = 0;
        this.draggedPiece = null;
        
        this.init();
    }

    init() {
        this.setupEventListeners();
    }

    setupEventListeners() {
        const imageUpload = document.getElementById('imageUpload');
        const difficultyBtns = document.querySelectorAll('.difficulty-btn');

        imageUpload.addEventListener('change', (e) => this.handleImageUpload(e));
        
        difficultyBtns.forEach(btn => {
            btn.addEventListener('click', (e) => this.selectDifficulty(e));
        });
    }

    handleImageUpload(event) {
        const file = event.target.files[0];
        if (!file) return;

        // Validate file type
        if (!file.type.startsWith('image/')) {
            alert('Please select a valid image file');
            return;
        }

        const reader = new FileReader();
        reader.onload = (e) => {
            this.currentImage = new Image();
            this.currentImage.onload = () => {
                console.log('Image loaded successfully');
                this.showDifficultySelector();
            };
            this.currentImage.onerror = () => {
                alert('Failed to load image');
            };
            this.currentImage.src = e.target.result;
        };
        reader.readAsDataURL(file);
    }

    showDifficultySelector() {
        const difficultySection = document.getElementById('difficultySection');
        difficultySection.style.display = 'block';
        
        // Scroll to difficulty section
        difficultySection.scrollIntoView({ behavior: 'smooth' });
    }

    selectDifficulty(event) {
        const btn = event.target.closest('.difficulty-btn');
        const level = parseInt(btn.dataset.level);
        const gridStr = btn.dataset.grid;
        
        this.difficulty = level;
        this.totalPieces = level;
        
        // Parse grid dimensions
        const [rows, cols] = gridStr.split('x').map(n => parseInt(n));
        this.grid = { rows, cols };
        
        this.startGame();
    }

    startGame() {
        // Hide setup section and show game area
        document.getElementById('setupSection').style.display = 'none';
        document.getElementById('gameArea').style.display = 'block';
        
        // Update piece counter
        this.updatePieceCounter();
        
        // Generate puzzle
        this.generatePuzzle();
        
        // Scroll to game area
        document.getElementById('gameArea').scrollIntoView({ behavior: 'smooth' });
    }

    generatePuzzle() {
        this.createPuzzleBoard();
        this.createPuzzlePieces();
    }

    createPuzzleBoard() {
        const puzzleBoard = document.getElementById('puzzleBoard');
        puzzleBoard.innerHTML = '';
        
        // Set grid layout
        puzzleBoard.style.gridTemplateRows = `repeat(${this.grid.rows}, 1fr)`;
        puzzleBoard.style.gridTemplateColumns = `repeat(${this.grid.cols}, 1fr)`;
        
        // Calculate slot dimensions based on image aspect ratio
        const aspectRatio = this.currentImage.width / this.currentImage.height;
        const maxBoardWidth = puzzleBoard.parentElement.clientWidth - 40;
        const boardWidth = Math.min(maxBoardWidth, 600);
        const boardHeight = boardWidth / aspectRatio;
        
        puzzleBoard.style.width = `${boardWidth}px`;
        puzzleBoard.style.height = `${boardHeight}px`;
        
        // Create slots
        for (let row = 0; row < this.grid.rows; row++) {
            for (let col = 0; col < this.grid.cols; col++) {
                const slot = document.createElement('div');
                slot.className = 'puzzle-slot';
                slot.dataset.row = row;
                slot.dataset.col = col;
                slot.dataset.pieceId = `${row}-${col}`;
                
                // Add drop event listeners
                this.addDropListeners(slot);
                
                puzzleBoard.appendChild(slot);
            }
        }
    }

    createPuzzlePieces() {
        const puzzleBoard = document.getElementById('puzzleBoard');
        const slots = puzzleBoard.querySelectorAll('.puzzle-slot');
        
        const canvas = document.createElement('canvas');
        const ctx = canvas.getContext('2d');
        
        // Calculate piece dimensions
        const pieceWidth = this.currentImage.width / this.grid.cols;
        const pieceHeight = this.currentImage.height / this.grid.rows;
        
        canvas.width = pieceWidth;
        canvas.height = pieceHeight;
        
        this.pieces = [];
        
        // Create pieces array with their correct positions
        const allPieces = [];
        for (let row = 0; row < this.grid.rows; row++) {
            for (let col = 0; col < this.grid.cols; col++) {
                allPieces.push({ row, col, correctRow: row, correctCol: col });
            }
        }
        
        // Shuffle pieces to random positions
        for (let i = allPieces.length - 1; i > 0; i--) {
            const j = Math.floor(Math.random() * (i + 1));
            [allPieces[i], allPieces[j]] = [allPieces[j], allPieces[i]];
        }
        
        // Ensure no piece is in its correct position initially
        let attempts = 0;
        let validShuffle = false;
        
        while (!validShuffle && attempts < 100) {
            validShuffle = true;
            attempts++;
            
            // Shuffle again
            for (let i = allPieces.length - 1; i > 0; i--) {
                const j = Math.floor(Math.random() * (i + 1));
                [allPieces[i], allPieces[j]] = [allPieces[j], allPieces[i]];
            }
            
            // Check if any piece is in its correct position
            for (let i = 0; i < allPieces.length; i++) {
                const piece = allPieces[i];
                const slotRow = Math.floor(i / this.grid.cols);
                const slotCol = i % this.grid.cols;
                
                if (piece.correctRow === slotRow && piece.correctCol === slotCol) {
                    validShuffle = false;
                    break;
                }
            }
        }
        
        // Place pieces in shuffled positions
        allPieces.forEach((pieceData, index) => {
            const { correctRow, correctCol } = pieceData;
            
            // Clear canvas
            ctx.clearRect(0, 0, pieceWidth, pieceHeight);
            
            // Draw piece of the image
            ctx.drawImage(
                this.currentImage,
                correctCol * pieceWidth, correctRow * pieceHeight, pieceWidth, pieceHeight,
                0, 0, pieceWidth, pieceHeight
            );
            
            // Create piece element
            const piece = document.createElement('div');
            piece.className = 'puzzle-piece';
            piece.dataset.correctRow = correctRow;
            piece.dataset.correctCol = correctCol;
            piece.dataset.pieceId = `${correctRow}-${correctCol}`;
            piece.style.backgroundImage = `url(${canvas.toDataURL()})`;
            piece.style.width = '100%';
            piece.style.height = '100%';
            piece.draggable = true;
            
            // Add drag event listeners
            this.addDragListeners(piece);
            
            // Place piece in shuffled slot
            const slot = slots[index];
            slot.innerHTML = '';
            slot.appendChild(piece);
            slot.dataset.currentPiece = piece.dataset.pieceId;
            
            this.pieces.push(piece);
        });
        
        // After placing all pieces, check if any ended up in correct positions
        setTimeout(() => {
            this.checkAllPiecePositions();
        }, 100);
    }

    addDragListeners(piece) {
        piece.addEventListener('dragstart', (e) => {
            // Don't allow dragging if piece is correctly placed
            if (piece.classList.contains('placed')) {
                e.preventDefault();
                return false;
            }
            
            this.draggedPiece = piece;
            piece.classList.add('dragging');
            e.dataTransfer.effectAllowed = 'move';
            e.dataTransfer.setData('text/html', piece.outerHTML);
        });

        piece.addEventListener('dragend', (e) => {
            piece.classList.remove('dragging');
            this.draggedPiece = null;
        });

        // Touch events for mobile
        piece.addEventListener('touchstart', (e) => {
            // Don't allow dragging if piece is correctly placed
            if (piece.classList.contains('placed')) {
                return;
            }
            
            this.draggedPiece = piece;
            piece.classList.add('dragging');
        });

        piece.addEventListener('touchend', (e) => {
            piece.classList.remove('dragging');
            this.draggedPiece = null;
        });
    }

    addDropListeners(slot) {
        slot.addEventListener('dragover', (e) => {
            e.preventDefault();
            e.dataTransfer.dropEffect = 'move';
        });

        slot.addEventListener('drop', (e) => {
            e.preventDefault();
            this.handlePieceDrop(slot);
        });

        // Touch events for mobile
        slot.addEventListener('touchmove', (e) => {
            e.preventDefault();
        });

        slot.addEventListener('touchend', (e) => {
            e.preventDefault();
            if (this.draggedPiece) {
                this.handlePieceDrop(slot);
            }
        });
    }

    handlePieceDrop(slot) {
        if (!this.draggedPiece) return;

        const draggedPieceParent = this.draggedPiece.parentElement;
        
        // If dropping on the same slot, do nothing
        if (slot === draggedPieceParent) {
            return;
        }

        // Always perform swap (or move to empty slot)
        this.swapPieces(this.draggedPiece, slot);
    }



    swapPieces(draggedPiece, targetSlot) {
        const draggedPieceParent = draggedPiece.parentElement;
        const targetPiece = targetSlot.querySelector('.puzzle-piece');
        
        // Don't allow swapping if target piece is correctly placed
        if (targetPiece && targetPiece.classList.contains('placed')) {
            this.bouncePieceBack(draggedPiece);
            return;
        }
        
        // Store original states before moving
        const draggedWasPlaced = draggedPiece.classList.contains('placed');
        const targetWasPlaced = targetPiece ? targetPiece.classList.contains('placed') : false;
        
        // If dragged piece was correctly placed, we need to subtract from counter
        if (draggedWasPlaced) {
            this.placedPieces--;
            this.updatePieceCounter();
        }
        
        // Move pieces
        targetSlot.innerHTML = '';
        targetSlot.appendChild(draggedPiece);
        
        if (targetPiece) {
            draggedPieceParent.innerHTML = '';
            draggedPieceParent.appendChild(targetPiece);
        }
        
        // Reset both pieces to movable state
        draggedPiece.draggable = true;
        draggedPiece.classList.remove('placed');
        if (targetPiece) {
            targetPiece.draggable = true;
            targetPiece.classList.remove('placed');
        }
        
        // Remove filled class from both slots
        draggedPieceParent.classList.remove('filled');
        targetSlot.classList.remove('filled');
        
        // Check if pieces are now in correct positions after swap
        setTimeout(() => {
            this.checkPiecePosition(draggedPiece, targetSlot);
            if (targetPiece) {
                this.checkPiecePosition(targetPiece, draggedPieceParent);
            }
        }, 10);
    }

    checkPiecePosition(piece, slot) {
        const pieceId = piece.dataset.pieceId;
        const slotId = slot.dataset.pieceId;
        
        console.log(`Checking piece ${pieceId} in slot ${slotId}`);
        
        if (pieceId === slotId && !piece.classList.contains('placed')) {
            console.log(`Piece ${pieceId} is correct! Locking it.`);
            
            // Piece is in correct position - lock it
            piece.draggable = false;
            piece.classList.add('placed');
            slot.classList.add('filled');
            
            // Add correct placement animation
            slot.classList.add('correct-placement');
            setTimeout(() => {
                slot.classList.remove('correct-placement');
            }, 600);
            
            // Update counter
            this.placedPieces++;
            this.updatePieceCounter();
            
            // Check if puzzle is complete
            if (this.placedPieces === this.totalPieces) {
                setTimeout(() => this.showSuccess(), 300);
            }
        }
    }

    checkAllPiecePositions() {
        const puzzleBoard = document.getElementById('puzzleBoard');
        const slots = puzzleBoard.querySelectorAll('.puzzle-slot');
        
        slots.forEach(slot => {
            const piece = slot.querySelector('.puzzle-piece');
            if (piece && !piece.classList.contains('placed')) {
                this.checkPiecePosition(piece, slot);
            }
        });
    }

    bouncePieceBack(piece) {
        // Add a subtle shake animation to indicate wrong placement
        piece.style.animation = 'shake 0.3s ease-in-out';
        setTimeout(() => {
            piece.style.animation = '';
        }, 300);
    }

    updatePieceCounter() {
        const counter = document.getElementById('pieceCounter');
        counter.textContent = `${this.placedPieces} / ${this.totalPieces} pieces placed`;
    }

    showSuccess() {
        const modal = document.getElementById('successModal');
        modal.style.display = 'flex';
    }

    resetGame() {
        // Hide success modal
        document.getElementById('successModal').style.display = 'none';
        
        // Show setup section
        document.getElementById('setupSection').style.display = 'block';
        document.getElementById('gameArea').style.display = 'none';
        document.getElementById('difficultySection').style.display = 'none';
        
        // Reset state
        this.currentImage = null;
        this.difficulty = null;
        this.placedPieces = 0;
        this.totalPieces = 0;
        this.pieces = [];
        
        // Clear file input
        document.getElementById('imageUpload').value = '';
        
        // Scroll to top
        window.scrollTo({ top: 0, behavior: 'smooth' });
    }
}

// Add shake animation CSS
const shakeCSS = `
@keyframes shake {
    0%, 100% { transform: translateX(0); }
    25% { transform: translateX(-5px); }
    75% { transform: translateX(5px); }
}
`;

// Add CSS to document
const style = document.createElement('style');
style.textContent = shakeCSS;
document.head.appendChild(style);

// Initialize game when page loads
document.addEventListener('DOMContentLoaded', () => {
    window.jigsawGame = new JigsawPuzzle();
});

// Global function for reset button
function resetGame() {
    window.jigsawGame.resetGame();
}
