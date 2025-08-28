// Grid settings
const GRID_ROWS = 25
const GRID_COLS = 50

// Global variables
let grid = []
let currentMode = "wall"
let currentAlgorithm = "bfs"
let isRunning = false
let isMousePressed = false
let animationSpeed = 50

// Important positions
let startPosition = { row: 12, col: 10 }
let endPosition = { row: 12, col: 40 }

// Initialize when page loads
document.addEventListener("DOMContentLoaded", () => {
  console.log("🚀 Pathfinding Visualizer Starting...")
  createGrid()
  setupControls()
  drawGrid()
  updateAlgorithmDisplay()
  console.log("✅ Ready to go!")
})

// Create the 2D grid array
function createGrid() {
  console.log("📋 Creating grid...")
  grid = []

  for (let row = 0; row < GRID_ROWS; row++) {
    const currentRow = []
    for (let col = 0; col < GRID_COLS; col++) {
      currentRow.push({
        row: row,
        col: col,
        isWall: false,
        isStart: false,
        isEnd: false,
        isVisited: false,
        isPath: false,
        distance: Number.POSITIVE_INFINITY,
        previousCell: null,
        heuristic: 0,
        fScore: Number.POSITIVE_INFINITY,
        visited: false,
      })
    }
    grid.push(currentRow)
  }

  // Set start and end positions
  grid[startPosition.row][startPosition.col].isStart = true
  grid[endPosition.row][endPosition.col].isEnd = true

  console.log("✅ Grid created:", GRID_ROWS, "x", GRID_COLS)
}

// Draw the grid on screen
function drawGrid() {
  const gridElement = document.getElementById("grid")
  gridElement.innerHTML = ""

  for (let row = 0; row < GRID_ROWS; row++) {
    const rowElement = document.createElement("div")
    rowElement.className = "grid-row"

    for (let col = 0; col < GRID_COLS; col++) {
      const cellElement = document.createElement("div")
      cellElement.className = "grid-cell " + getCellClass(grid[row][col])
      cellElement.dataset.row = row
      cellElement.dataset.col = col

      cellElement.addEventListener("mousedown", handleCellMouseDown)
      cellElement.addEventListener("mouseenter", handleCellMouseEnter)

      rowElement.appendChild(cellElement)
    }

    gridElement.appendChild(rowElement)
  }

  document.addEventListener("mouseup", () => {
    isMousePressed = false
  })
}

// Get CSS class for cell
function getCellClass(cell) {
  if (cell.isStart) return "start"
  if (cell.isEnd) return "end"
  if (cell.isWall) return "wall"
  if (cell.isPath) return "path"
  if (cell.isVisited) return "visited"
  return "empty"
}

// Handle mouse events
function handleCellMouseDown(event) {
  if (isRunning) return
  isMousePressed = true
  const row = Number.parseInt(event.target.dataset.row)
  const col = Number.parseInt(event.target.dataset.col)
  handleCellClick(row, col)
}

function handleCellMouseEnter(event) {
  if (!isMousePressed || isRunning) return
  if (currentMode === "wall") {
    const row = Number.parseInt(event.target.dataset.row)
    const col = Number.parseInt(event.target.dataset.col)
    handleCellClick(row, col)
  }
}

function handleCellClick(row, col) {
  const cell = grid[row][col]

  if (currentMode === "start") {
    grid[startPosition.row][startPosition.col].isStart = false
    cell.isStart = true
    cell.isWall = false
    startPosition = { row: row, col: col }
  } else if (currentMode === "end") {
    grid[endPosition.row][endPosition.col].isEnd = false
    cell.isEnd = true
    cell.isWall = false
    endPosition = { row: row, col: col }
  } else if (currentMode === "wall") {
    if (!cell.isStart && !cell.isEnd) {
      cell.isWall = !cell.isWall
    }
  }

  drawGrid()
}

// Setup controls
function setupControls() {
  console.log("🎮 Setting up controls...")

  document.getElementById("algorithmSelect").addEventListener("change", (e) => {
    currentAlgorithm = e.target.value
    updateAlgorithmDisplay()
    console.log("🔄 Algorithm changed to:", currentAlgorithm)
  })

  document.getElementById("speedSlider").addEventListener("input", (e) => {
    animationSpeed = Number.parseInt(e.target.value)
  })

  document.getElementById("wallMode").addEventListener("click", () => setMode("wall"))
  document.getElementById("startMode").addEventListener("click", () => setMode("start"))
  document.getElementById("endMode").addEventListener("click", () => setMode("end"))
  document.getElementById("randomMaze").addEventListener("click", generateRandomMaze)

  document.getElementById("startButton").addEventListener("click", startPathfinding)
  document.getElementById("clearButton").addEventListener("click", clearPath)
  document.getElementById("resetButton").addEventListener("click", resetGrid)

  console.log("✅ Controls ready!")
}

// Set mode
function setMode(newMode) {
  currentMode = newMode

  document.querySelectorAll(".mode-button").forEach((btn) => {
    btn.classList.remove("active")
  })

  if (newMode === "wall") {
    document.getElementById("wallMode").classList.add("active")
  } else if (newMode === "start") {
    document.getElementById("startMode").classList.add("active")
  } else if (newMode === "end") {
    document.getElementById("endMode").classList.add("active")
  }

  console.log("🎯 Mode changed to:", newMode)
}

// Update algorithm display
function updateAlgorithmDisplay() {
  const bfsBadge = document.getElementById("bfsSelected")
  const dijkstraBadge = document.getElementById("dijkstraSelected")
  const astarBadge = document.getElementById("astarSelected")

  // Hide all badges first
  bfsBadge.classList.add("hidden")
  dijkstraBadge.classList.add("hidden")
  astarBadge.classList.add("hidden")

  // Show the selected one
  if (currentAlgorithm === "bfs") {
    bfsBadge.classList.remove("hidden")
  } else if (currentAlgorithm === "dijkstra") {
    dijkstraBadge.classList.remove("hidden")
  } else if (currentAlgorithm === "astar") {
    astarBadge.classList.remove("hidden")
  }
}

// Generate random maze
function generateRandomMaze() {
  if (isRunning) return
  console.log("🎲 Generating random maze...")

  clearPath()

  // Generate random walls (about 30% of cells)
  for (let row = 0; row < GRID_ROWS; row++) {
    for (let col = 0; col < GRID_COLS; col++) {
      const cell = grid[row][col]
      if (!cell.isStart && !cell.isEnd && Math.random() < 0.3) {
        cell.isWall = true
      }
    }
  }

  drawGrid()
  console.log("✅ Random maze generated!")
}

// Start pathfinding
async function startPathfinding() {
  if (isRunning) return

  console.log("🏃 Starting pathfinding with", currentAlgorithm)

  isRunning = true
  updateButtonStates()
  clearPath()

  const startCell = grid[startPosition.row][startPosition.col]
  const endCell = grid[endPosition.row][endPosition.col]

  let visitedCells
  if (currentAlgorithm === "bfs") {
    visitedCells = bfsAlgorithm(startCell, endCell)
  } else if (currentAlgorithm === "dijkstra") {
    visitedCells = dijkstraAlgorithm(startCell, endCell)
  } else {
    visitedCells = aStarAlgorithm(startCell, endCell)
  }

  const finalPath = getPath(endCell)
  await animateSearch(visitedCells, finalPath)

  // Check if path was found
  const pathFound = finalPath.length > 1 || (finalPath.length === 1 && finalPath[0] === endCell)

  if (!pathFound) {
    showNoPathMessage()
    updateStatistics(visitedCells.length, 0)
  } else {
    updateStatistics(visitedCells.length, finalPath.length)
  }

  isRunning = false
  updateButtonStates()

  console.log(pathFound ? "✅ Pathfinding complete!" : "❌ No path found!")
}

// Animate search
async function animateSearch(visitedCells, finalPath) {
  const delay = 101 - animationSpeed

  for (let i = 0; i < visitedCells.length; i++) {
    await sleep(delay)
    const cell = visitedCells[i]
    if (!cell.isStart && !cell.isEnd) {
      cell.isVisited = true
      updateSingleCell(cell.row, cell.col)
    }
  }

  for (let i = 0; i < finalPath.length; i++) {
    await sleep(50)
    const cell = finalPath[i]
    if (!cell.isStart && !cell.isEnd) {
      cell.isPath = true
      updateSingleCell(cell.row, cell.col)
    }
  }
}

// Helper functions
function updateSingleCell(row, col) {
  const cellElement = document.querySelector(`[data-row="${row}"][data-col="${col}"]`)
  if (cellElement) {
    cellElement.className = "grid-cell " + getCellClass(grid[row][col])
  }
}

function getPath(endCell) {
  const path = []
  let currentCell = endCell

  while (currentCell !== null) {
    path.unshift(currentCell)
    currentCell = currentCell.previousCell
  }

  return path
}

function clearPath() {
  for (let row = 0; row < GRID_ROWS; row++) {
    for (let col = 0; col < GRID_COLS; col++) {
      const cell = grid[row][col]
      cell.isVisited = false
      cell.isPath = false
      cell.distance = Number.POSITIVE_INFINITY
      cell.previousCell = null
      cell.heuristic = 0
      cell.fScore = Number.POSITIVE_INFINITY
      cell.visited = false
    }
  }
  drawGrid()
  updateStatistics(0, 0)
}

function resetGrid() {
  if (isRunning) return
  createGrid()
  drawGrid()
  updateStatistics(0, 0)
  console.log("🔄 Grid reset")
}

function updateButtonStates() {
  const startBtn = document.getElementById("startButton")
  const clearBtn = document.getElementById("clearButton")
  const resetBtn = document.getElementById("resetButton")
  const algorithmSelect = document.getElementById("algorithmSelect")
  const randomMazeBtn = document.getElementById("randomMaze")

  if (isRunning) {
    startBtn.textContent = "⏸ Running..."
    startBtn.disabled = true
    clearBtn.disabled = true
    resetBtn.disabled = true
    algorithmSelect.disabled = true
    randomMazeBtn.disabled = true
  } else {
    startBtn.textContent = "▶ Start"
    startBtn.disabled = false
    clearBtn.disabled = false
    resetBtn.disabled = false
    algorithmSelect.disabled = false
    randomMazeBtn.disabled = false
  }
}

function updateStatistics(visited, pathLength) {
  document.getElementById("visitedCount").textContent = visited
  document.getElementById("pathLength").textContent = pathLength
}

function sleep(ms) {
  return new Promise((resolve) => setTimeout(resolve, ms))
}

function getNeighbors(cell) {
  const neighbors = []
  const row = cell.row
  const col = cell.col

  if (row > 0) neighbors.push(grid[row - 1][col])
  if (row < GRID_ROWS - 1) neighbors.push(grid[row + 1][col])
  if (col > 0) neighbors.push(grid[row][col - 1])
  if (col < GRID_COLS - 1) neighbors.push(grid[row][col + 1])

  return neighbors
}

function showNoPathMessage() {
  const messageDiv = document.createElement("div")
  messageDiv.innerHTML = `
    <div style="
      position: fixed;
      top: 50%;
      left: 50%;
      transform: translate(-50%, -50%);
      background: #ef4444;
      color: white;
      padding: 20px 40px;
      border-radius: 10px;
      font-size: 18px;
      font-weight: bold;
      box-shadow: 0 4px 20px rgba(0,0,0,0.3);
      z-index: 1000;
      animation: fadeInOut 3s ease-in-out;
    ">
      🚫 No Path Found!<br>
      <small style="font-size: 14px; font-weight: normal;">The target is unreachable</small>
    </div>
    <style>
      @keyframes fadeInOut {
        0% { opacity: 0; transform: translate(-50%, -50%) scale(0.8); }
        20% { opacity: 1; transform: translate(-50%, -50%) scale(1); }
        80% { opacity: 1; transform: translate(-50%, -50%) scale(1); }
        100% { opacity: 0; transform: translate(-50%, -50%) scale(0.8); }
      }
    </style>
  `

  document.body.appendChild(messageDiv)
  setTimeout(() => {
    document.body.removeChild(messageDiv)
  }, 3000)
}

// Algorithm implementations (simplified for this context)
function bfsAlgorithm(startCell, endCell) {
  const visitedInOrder = []
  const queue = [startCell]

  startCell.visited = true
  startCell.distance = 0

  while (queue.length > 0) {
    const currentCell = queue.shift()
    visitedInOrder.push(currentCell)

    if (currentCell === endCell) break

    const neighbors = getNeighbors(currentCell)
    for (const neighbor of neighbors) {
      if (neighbor.visited || neighbor.isWall) continue

      neighbor.visited = true
      neighbor.distance = currentCell.distance + 1
      neighbor.previousCell = currentCell
      queue.push(neighbor)
    }
  }

  return visitedInOrder
}

function dijkstraAlgorithm(startCell, endCell) {
  const visitedInOrder = []
  startCell.distance = 0
  const unvisitedCells = []

  for (let row = 0; row < GRID_ROWS; row++) {
    for (let col = 0; col < GRID_COLS; col++) {
      unvisitedCells.push(grid[row][col])
    }
  }

  while (unvisitedCells.length > 0) {
    unvisitedCells.sort((a, b) => a.distance - b.distance)
    const closestCell = unvisitedCells.shift()

    if (closestCell.isWall) continue
    if (closestCell.distance === Number.POSITIVE_INFINITY) break

    closestCell.visited = true
    visitedInOrder.push(closestCell)

    if (closestCell === endCell) break

    const neighbors = getNeighbors(closestCell)
    for (const neighbor of neighbors) {
      if (!neighbor.visited && !neighbor.isWall) {
        neighbor.distance = closestCell.distance + 1
        neighbor.previousCell = closestCell
      }
    }
  }

  return visitedInOrder
}

function aStarAlgorithm(startCell, endCell) {
  const visitedInOrder = []
  const openSet = [startCell]

  startCell.distance = 0
  startCell.heuristic = Math.abs(startCell.row - endCell.row) + Math.abs(startCell.col - endCell.col)
  startCell.fScore = startCell.distance + startCell.heuristic

  while (openSet.length > 0) {
    openSet.sort((a, b) => a.fScore - b.fScore)
    const current = openSet.shift()

    if (current.isWall) continue

    current.visited = true
    visitedInOrder.push(current)

    if (current === endCell) break

    const neighbors = getNeighbors(current)
    for (const neighbor of neighbors) {
      if (neighbor.visited || neighbor.isWall) continue

      const tentativeDistance = current.distance + 1

      if (tentativeDistance < neighbor.distance) {
        neighbor.previousCell = current
        neighbor.distance = tentativeDistance
        neighbor.heuristic = Math.abs(neighbor.row - endCell.row) + Math.abs(neighbor.col - endCell.col)
        neighbor.fScore = neighbor.distance + neighbor.heuristic

        if (!openSet.includes(neighbor)) {
          openSet.push(neighbor)
        }
      }
    }
  }

  return visitedInOrder
}

console.log("📜 Main script loaded")
