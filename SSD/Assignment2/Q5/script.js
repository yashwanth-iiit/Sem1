// Data Dictionary Generator - Learning Version
class DataDictionaryGenerator {
    constructor() {
        // Store our data and state
        this.currentSchema = null;
        this.currentDiagram = null;
        
        // Initialize when page loads
        this.init();
    }

    init() {
        console.log('🚀 Data Dictionary Generator starting...');
        
        // Set up all our event listeners
        this.setupEventListeners();
        
        // Load sample data for learning
        this.loadSampleData();
    }

    setupEventListeners() {
        // Tab switching functionality
        const tabBtns = document.querySelectorAll('.tab-btn');
        tabBtns.forEach(btn => {
            btn.addEventListener('click', (e) => this.switchTab(e.target.dataset.tab));
        });

        // File upload handling
        const fileUpload = document.getElementById('jsonFileUpload');
        fileUpload.addEventListener('change', (e) => this.handleFileUpload(e));

        // Button handlers
        document.getElementById('generateBtn').addEventListener('click', () => this.generateDictionary());
        document.getElementById('loadSampleBtn').addEventListener('click', () => this.loadSampleData());
        document.getElementById('clearBtn').addEventListener('click', () => this.clearInput());
        
        // Export handlers
        document.getElementById('exportHtmlBtn').addEventListener('click', () => this.exportAsHTML());
        document.getElementById('exportPdfBtn').addEventListener('click', () => this.exportAsPDF());
    }

    // Tab Switching : This function shows/hides different sections of our interface
    switchTab(tabName) {
        console.log(`Switching to tab: ${tabName}`);
        
        // Remove active class from all tabs and content
        document.querySelectorAll('.tab-btn').forEach(btn => btn.classList.remove('active'));
        document.querySelectorAll('.tab-content').forEach(content => content.classList.remove('active'));
        
        // Add active class to clicked tab and corresponding content
        document.querySelector(`[data-tab="${tabName}"]`).classList.add('active');
        document.getElementById(tabName).classList.add('active');
    }

    // File Upload Handling : This reads JSON files and puts the content into our textarea
    handleFileUpload(event) {
        const file = event.target.files[0];
        if (!file) return;

        console.log('📁 File selected:', file.name);

        // Check if it's a JSON file
        if (!file.name.endsWith('.json')) {
            this.showMessage('Please select a JSON file', 'error');
            return;
        }

        // Read the file content
        const reader = new FileReader();
        reader.onload = (e) => {
            const content = e.target.result;
            document.getElementById('jsonInput').value = content;
            document.getElementById('fileStatus').textContent = `✅ ${file.name} loaded`;
            this.showMessage('File loaded successfully! Click "Generate Dictionary" to process.', 'success');
        };
        
        reader.onerror = () => {
            this.showMessage('Error reading file', 'error');
        };
        
        reader.readAsText(file);
    }

    // JSON Parsing and Validation
    generateDictionary() {
        console.log('🔄 Starting dictionary generation...');
        
        // Get the JSON from the textarea
        const jsonText = document.getElementById('jsonInput').value.trim();
        
        if (!jsonText) {
            this.showMessage('Please enter or upload a JSON schema first', 'error');
            return;
        }

        try {
            // Try to parse the JSON
            const schema = JSON.parse(jsonText);
            console.log('✅ JSON parsed successfully:', schema);
            
            // Validate the schema structure
            if (this.validateSchema(schema)) {
                this.currentSchema = schema;
                this.generateVisualization();
                this.switchTab('results');
            }
            
        } catch (error) {
            console.error('❌ JSON parsing error:', error);
            this.showMessage(`Invalid JSON: ${error.message}`, 'error');
        }
    }

    // Data Validation We need to check if the JSON has the right structure
    validateSchema(schema) {
        console.log('🔍 Validating schema structure...');
        
        // Check if required fields exist
        if (!schema.database) {
            this.showMessage('Missing "database" field in JSON', 'error');
            return false;
        }
        
        if (!schema.tables || !Array.isArray(schema.tables)) {
            this.showMessage('Missing or invalid "tables" field in JSON', 'error');
            return false;
        }
        
        if (schema.tables.length === 0) {
            this.showMessage('No tables found in schema', 'error');
            return false;
        }
        
        // Check each table structure
        for (let table of schema.tables) {
            if (!table.name) {
                this.showMessage('Table missing "name" field', 'error');
                return false;
            }
            
            if (!table.columns || !Array.isArray(table.columns)) {
                this.showMessage(`Table "${table.name}" missing or invalid "columns" field`, 'error');
                return false;
            }
        }
        
        console.log('✅ Schema validation passed');
        this.showMessage('Schema validated successfully!', 'success');
        return true;
    }

    // Visualization Generation
    generateVisualization() {
        console.log('🎨 Generating visualization...');
        
        // Clear previous results
        const diagramContainer = document.getElementById('diagramContainer');
        const dictionaryContainer = document.getElementById('dictionaryContainer');
        
        diagramContainer.innerHTML = '';
        dictionaryContainer.innerHTML = '';
        
        // Generate the ER diagram
        this.generateERDiagram();
        
        // Generate the data dictionary tables
        this.generateDataDictionary();
        
        // Show export buttons
        document.querySelector('.export-buttons').style.display = 'flex';
        
        console.log('✅ Visualization generated successfully');
    }

    // ER Diagram Generation with Relationships
    generateERDiagram() {
        console.log('📊 Creating ER diagram with relationships...');
        
        const container = document.getElementById('diagramContainer');
        
        // Create SVG element
        const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
        svg.setAttribute('width', '100%');
        svg.setAttribute('height', '600');
        svg.setAttribute('viewBox', '0 0 1200 600'); // Fixed viewBox for consistent coordinates
        svg.style.border = '1px solid #2dd4bf';
        svg.style.borderRadius = '8px';
        svg.style.background = '#ffffff';
        
        // Store SVG dimensions for boundary checking
        this.svgBounds = { width: 1200, height: 600 };
        
        // Add subtle boundary indicator
        const boundary = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
        boundary.setAttribute('x', '10');
        boundary.setAttribute('y', '10');
        boundary.setAttribute('width', '1180');
        boundary.setAttribute('height', '580');
        boundary.setAttribute('fill', 'none');
        boundary.setAttribute('stroke', '#e5e7eb');
        boundary.setAttribute('stroke-width', '1');
        boundary.setAttribute('stroke-dasharray', '5,5');
        boundary.setAttribute('opacity', '0.3');
        svg.appendChild(boundary);
        
        // Store table positions for drawing relationships
        const tablePositions = {};
        
        let x = 30;
        let y = 30;
        
        // Draw each table as a rectangle
        this.currentSchema.tables.forEach((table, index) => {
            const tableGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
            
            // 🎯 NEW CONCEPT: Make tables draggable
            tableGroup.setAttribute('class', 'draggable-table');
            tableGroup.setAttribute('data-table-name', table.name);
            tableGroup.style.cursor = 'move';
            
            // Calculate table dimensions dynamically based on content
            const tableWidth = 220; // Increased for better content fit
            const headerHeight = 35; // Increased for better header fit
            const rowHeight = 22;    // Standard row height
            const tableHeight = headerHeight + (table.columns.length * rowHeight);
            
            // Draw table rectangle
            const rect = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
            rect.setAttribute('x', x);
            rect.setAttribute('y', y);
            rect.setAttribute('width', tableWidth);
            rect.setAttribute('height', tableHeight);
            rect.setAttribute('fill', '#f8fffb');
            rect.setAttribute('stroke', '#2dd4bf');
            rect.setAttribute('stroke-width', '2');
            
            // Draw table header
            const headerRect = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
            headerRect.setAttribute('x', x);
            headerRect.setAttribute('y', y);
            headerRect.setAttribute('width', tableWidth);
            headerRect.setAttribute('height', headerHeight);
            headerRect.setAttribute('fill', '#2dd4bf');
            
            // Table name text - centered and properly positioned
            const titleText = document.createElementNS('http://www.w3.org/2000/svg', 'text');
            titleText.setAttribute('x', x + tableWidth / 2);
            titleText.setAttribute('y', y + 23);
            titleText.setAttribute('fill', 'white');
            titleText.setAttribute('font-weight', 'bold');
            titleText.setAttribute('text-anchor', 'middle');
            titleText.setAttribute('font-size', '14');
            titleText.textContent = table.name;
            
            // Add to group
            tableGroup.appendChild(rect);
            tableGroup.appendChild(headerRect);
            tableGroup.appendChild(titleText);
            
            // Draw columns with text wrapping instead of truncation
            table.columns.forEach((column, colIndex) => {
                const columnY = y + headerHeight + (colIndex * rowHeight);
                
                // Add key indicators
                let prefix = '';
                if (column.isPrimaryKey) prefix = '🔑 ';
                else if (column.isUnique) prefix = '⭐ ';
                
                const displayText = `${prefix}${column.name} (${column.type})`;
                
                // Create text element for column
                const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
                text.setAttribute('x', x + 8);
                text.setAttribute('y', columnY + 16);
                text.setAttribute('fill', '#07323a');
                text.setAttribute('font-size', '11');
                
                // Truncate long text to fit within table width
                const maxLength = Math.floor((tableWidth - 20) / 6); // Approximate characters that fit
                const truncatedText = displayText.length > maxLength 
                    ? displayText.substring(0, maxLength - 3) + '...' 
                    : displayText;
                
                text.textContent = truncatedText;
                tableGroup.appendChild(text);
            });
            
            svg.appendChild(tableGroup);
            
            // 🎯 LEARNING: Store table position for drawing relationships
            tablePositions[table.name] = {
                x: x,
                y: y,
                width: tableWidth,
                height: tableHeight,
                centerX: x + tableWidth / 2,
                centerY: y + tableHeight / 2
            };
            
            // Position next table with better spacing
            x += tableWidth + 40;
            if (x > 900) { // Adjust for our 1200px viewBox
                x = 30;
                y += tableHeight + 40;
            }
        });
        
        // 🎯 NEW CONCEPT: Draw relationship lines
        this.drawRelationships(svg, tablePositions);
        
        // 🎯 NEW CONCEPT: Make tables draggable
        this.makeDraggable(svg, tablePositions);
        
        container.appendChild(svg);
    }

    /* 
    🎯 NEW CONCEPT: Drawing Relationship Lines
    This function connects tables based on their relationships
    */
    drawRelationships(svg, tablePositions) {
        console.log('🔗 Drawing relationships...');
        
        // Check if we have relationships in our schema
        if (!this.currentSchema.relationships || this.currentSchema.relationships.length === 0) {
            console.log('ℹ️ No relationships found in schema');
            return;
        }
        
        this.currentSchema.relationships.forEach(relationship => {
            // Handle both old format (from/to) and new format (fromTable/toTable)
            let fromTable, fromColumn, toTable, toColumn;
            
            if (relationship.from && relationship.to) {
                // Old format: "orders.customer_id" -> ["orders", "customer_id"]
                [fromTable, fromColumn] = relationship.from.split('.');
                [toTable, toColumn] = relationship.to.split('.');
            } else {
                // New format: direct properties
                fromTable = relationship.fromTable;
                fromColumn = relationship.fromColumn;
                toTable = relationship.toTable;
                toColumn = relationship.toColumn;
            }
            
            console.log(`Drawing line from ${fromTable} to ${toTable}`);
            
            // Get table positions
            const fromPos = tablePositions[fromTable];
            const toPos = tablePositions[toTable];
            
            if (fromPos && toPos) {
                this.drawRelationshipLine(svg, fromPos, toPos, relationship);
            }
        });
    }

    /* 
    🎯 CONCEPT: SVG Line Drawing - Edge to Edge
    Calculate proper connection points on the edges of boxes
    */
    drawRelationshipLine(svg, fromPos, toPos, relationship) {
        // Create a group for this relationship
        const relationshipGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
        relationshipGroup.setAttribute('class', 'relationship');
        
        // Calculate connection points on the edges of the boxes
        const connectionPoints = this.calculateEdgeConnectionPoints(fromPos, toPos);
        const x1 = connectionPoints.x1;
        const y1 = connectionPoints.y1;
        const x2 = connectionPoints.x2;
        const y2 = connectionPoints.y2;
        
        // Create simple center-to-center line
        const line = document.createElementNS('http://www.w3.org/2000/svg', 'line');
        line.setAttribute('x1', Math.round(x1));
        line.setAttribute('y1', Math.round(y1));
        line.setAttribute('x2', Math.round(x2));
        line.setAttribute('y2', Math.round(y2));
        line.setAttribute('stroke', '#06b6d4');
        line.setAttribute('stroke-width', '2');
        line.setAttribute('stroke-dasharray', '5,5'); // Dashed line
        
        // Create arrow at the END point (center of destination box side)
        const angle = Math.atan2(y2 - y1, x2 - x1) * (180 / Math.PI);
        
        // Create arrow as a polygon positioned at x2, y2 (center of destination side)
        const arrow = document.createElementNS('http://www.w3.org/2000/svg', 'polygon');
        arrow.setAttribute('points', '-8,-4 0,0 -8,4'); // Arrow pointing right
        arrow.setAttribute('fill', '#06b6d4');
        arrow.setAttribute('stroke', '#06b6d4');
        arrow.setAttribute('stroke-width', '1');
        arrow.setAttribute('transform', `translate(${x2}, ${y2}) rotate(${angle})`);
        
        // Add arrow to the relationship group
        relationshipGroup.appendChild(arrow);
        
        // Add relationship type label (above the line)
        const labelX = (x1 + x2) / 2;
        const labelY = (y1 + y2) / 2;
        
        const typeLabel = document.createElementNS('http://www.w3.org/2000/svg', 'text');
        typeLabel.setAttribute('x', labelX);
        typeLabel.setAttribute('y', labelY - 8);
        typeLabel.setAttribute('text-anchor', 'middle');
        typeLabel.setAttribute('fill', '#06b6d4');
        typeLabel.setAttribute('font-size', '10');
        typeLabel.setAttribute('font-weight', 'bold');
        typeLabel.textContent = relationship.type || 'one-to-many';
        
        // Add key relationship info (below the line)
        let fromTable, fromColumn, toTable, toColumn;
        
        if (relationship.from && relationship.to) {
            // Old format: "orders.customer_id" -> ["orders", "customer_id"]
            [fromTable, fromColumn] = relationship.from.split('.');
            [toTable, toColumn] = relationship.to.split('.');
        } else {
            // New format: direct properties
            fromTable = relationship.fromTable;
            fromColumn = relationship.fromColumn;
            toTable = relationship.toTable;
            toColumn = relationship.toColumn;
        }
        
        const keyLabel = document.createElementNS('http://www.w3.org/2000/svg', 'text');
        keyLabel.setAttribute('x', labelX);
        keyLabel.setAttribute('y', labelY + 12);
        keyLabel.setAttribute('text-anchor', 'middle');
        keyLabel.setAttribute('fill', '#4f6b68');
        keyLabel.setAttribute('font-size', '9');
        keyLabel.setAttribute('font-style', 'italic');
        keyLabel.textContent = `${fromColumn} → ${toColumn}`;
        
        // Add background rectangles for label readability
        const typeLabelBg = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
        const typeText = relationship.type || 'one-to-many';
        const typeWidth = typeText.length * 6 + 8;
        typeLabelBg.setAttribute('x', labelX - typeWidth/2);
        typeLabelBg.setAttribute('y', labelY - 18);
        typeLabelBg.setAttribute('width', typeWidth);
        typeLabelBg.setAttribute('height', '14');
        typeLabelBg.setAttribute('fill', 'white');
        typeLabelBg.setAttribute('stroke', '#06b6d4');
        typeLabelBg.setAttribute('stroke-width', '1');
        typeLabelBg.setAttribute('rx', '3');
        
        const keyLabelBg = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
        const keyText = `${fromColumn} → ${toColumn}`;
        const keyWidth = keyText.length * 5 + 8;
        keyLabelBg.setAttribute('x', labelX - keyWidth/2);
        keyLabelBg.setAttribute('y', labelY + 4);
        keyLabelBg.setAttribute('width', keyWidth);
        keyLabelBg.setAttribute('height', '12');
        keyLabelBg.setAttribute('fill', '#f8fffb');
        keyLabelBg.setAttribute('stroke', '#4f6b68');
        keyLabelBg.setAttribute('stroke-width', '0.5');
        keyLabelBg.setAttribute('rx', '2');
        
        // Add to group in correct order (backgrounds first)
        relationshipGroup.appendChild(line);
        relationshipGroup.appendChild(typeLabelBg);
        relationshipGroup.appendChild(keyLabelBg);
        relationshipGroup.appendChild(typeLabel);
        relationshipGroup.appendChild(keyLabel);
        
        // Add to SVG
        svg.appendChild(relationshipGroup);
    }

    /* 
    🎯 FIXED: SVG Markers (Arrows)
    Create properly positioned arrow markers
    */
    createArrowMarker(svg, id) {
        // Create defs section if it doesn't exist
        let defs = svg.querySelector('defs');
        if (!defs) {
            defs = document.createElementNS('http://www.w3.org/2000/svg', 'defs');
            svg.appendChild(defs);
        }
        
        // Create arrow marker with correct positioning
        const marker = document.createElementNS('http://www.w3.org/2000/svg', 'marker');
        marker.setAttribute('id', id);
        marker.setAttribute('markerWidth', '8');
        marker.setAttribute('markerHeight', '8');
        marker.setAttribute('refX', '7');  // Position arrow at the end of line
        marker.setAttribute('refY', '4');  // Center the arrow vertically
        marker.setAttribute('orient', 'auto');
        marker.setAttribute('markerUnits', 'strokeWidth');
        
        const arrow = document.createElementNS('http://www.w3.org/2000/svg', 'path');
        arrow.setAttribute('d', 'M1,1 L1,7 L7,4 z');  // Better arrow shape
        arrow.setAttribute('fill', '#06b6d4');
        arrow.setAttribute('stroke', '#06b6d4');
        arrow.setAttribute('stroke-width', '1');
        
        marker.appendChild(arrow);
        defs.appendChild(marker);
    }

    /* 
    🎯 AGGRESSIVE EDGE CONNECTION: Precise box-to-box arrow positioning
    This function calculates EXACT connection points on box edges
    */
    calculateEdgeConnectionPoints(fromPos, toPos) {
        // 🎯 VALIDATION: Ensure positions are valid
        if (!fromPos || !toPos || !fromPos.width || !fromPos.height || !toPos.width || !toPos.height) {
            console.error('Invalid position data:', fromPos, toPos);
            return { x1: 0, y1: 0, x2: 0, y2: 0 };
        }
        
        // Calculate precise center points
        const fromCenterX = fromPos.x + (fromPos.width / 2);
        const fromCenterY = fromPos.y + (fromPos.height / 2);
        const toCenterX = toPos.x + (toPos.width / 2);
        const toCenterY = toPos.y + (toPos.height / 2);
        
        // Calculate direction vector
        const deltaX = toCenterX - fromCenterX;
        const deltaY = toCenterY - fromCenterY;
        
        // 🎯 AGGRESSIVE: Find intersection points with box edges
        const fromEdge = this.findBoxEdgeIntersection(fromPos, fromCenterX, fromCenterY, deltaX, deltaY, true);
        const toEdge = this.findBoxEdgeIntersection(toPos, toCenterX, toCenterY, -deltaX, -deltaY, false);
        
        // 🎯 VALIDATION: Verify connection points are on box boundaries
        this.validateConnectionPoints(fromEdge, toEdge, fromPos, toPos);
        
        return {
            x1: Math.round(fromEdge.x),
            y1: Math.round(fromEdge.y),
            x2: Math.round(toEdge.x),
            y2: Math.round(toEdge.y)
        };
    }
    
    /* 
    🎯 PRECISE MIDPOINTS: Calculate exact midpoints of box sides
    Always connects arrows to the exact middle of box edges
    */
    findBoxEdgeIntersection(boxPos, centerX, centerY, deltaX, deltaY, isSource) {
        const { x, y, width, height } = boxPos;
        
        // 🎯 PRECISE MIDPOINT CALCULATION: Always use exact middle of sides
        const sideMidpoints = {
            leftMid: { x: x, y: y + (height / 2) },           // Left side midpoint
            rightMid: { x: x + width, y: y + (height / 2) },  // Right side midpoint  
            topMid: { x: x + (width / 2), y: y },             // Top side midpoint
            bottomMid: { x: x + (width / 2), y: y + height }  // Bottom side midpoint
        };
        
        // 🎯 SMART EDGE SELECTION: Choose the closest edge based on direction
        if (Math.abs(deltaX) > Math.abs(deltaY)) {
            // Horizontal movement dominant - use left/right sides
            if (deltaX > 0) {
                return sideMidpoints.rightMid; // Arrow pointing right
            } else {
                return sideMidpoints.leftMid;  // Arrow pointing left
            }
        } else {
            // Vertical movement dominant - use top/bottom sides
            if (deltaY > 0) {
                return sideMidpoints.bottomMid; // Arrow pointing down
            } else {
                return sideMidpoints.topMid;    // Arrow pointing up
            }
        }
    }
    
    /* 
    🎯 AGGRESSIVE VALIDATION: Check if arrows touch box edges
    */
    validateConnectionPoints(fromEdge, toEdge, fromPos, toPos) {
        // Check if FROM point is exactly on FROM box edge
        const fromValid = (
            (fromEdge.x === fromPos.x || fromEdge.x === fromPos.x + fromPos.width ||
             fromEdge.y === fromPos.y || fromEdge.y === fromPos.y + fromPos.height) &&
            fromEdge.x >= fromPos.x && fromEdge.x <= fromPos.x + fromPos.width &&
            fromEdge.y >= fromPos.y && fromEdge.y <= fromPos.y + fromPos.height
        );
        
        // Check if TO point is exactly on TO box edge
        const toValid = (
            (toEdge.x === toPos.x || toEdge.x === toPos.x + toPos.width ||
             toEdge.y === toPos.y || toEdge.y === toPos.y + toPos.height) &&
            toEdge.x >= toPos.x && toEdge.x <= toPos.x + toPos.width &&
            toEdge.y >= toPos.y && toEdge.y <= toPos.y + toPos.height
        );
        
        if (!fromValid) {
            console.warn('FROM arrow point not touching box edge:', fromEdge, fromPos);
        }
        if (!toValid) {
            console.warn('TO arrow point not touching box edge:', toEdge, toPos);
        }
        
        return fromValid && toValid;
    }
    
    /* 
    🎯 AGGRESSIVE ARROW VALIDATION: Check all arrows during drag
    Continuously validates that every arrow touches box edges properly
    */
    aggressiveArrowValidation(svg, tablePositions) {
        if (!this.currentSchema || !this.currentSchema.relationships) return;
        
        let allValid = true;
        const validationResults = [];
        
        this.currentSchema.relationships.forEach((relationship, index) => {
            // Handle both old format (from/to) and new format (fromTable/toTable)
            let fromTable, fromColumn, toTable, toColumn;
            
            if (relationship.from && relationship.to) {
                [fromTable, fromColumn] = relationship.from.split('.');
                [toTable, toColumn] = relationship.to.split('.');
            } else {
                fromTable = relationship.fromTable;
                fromColumn = relationship.fromColumn;
                toTable = relationship.toTable;
                toColumn = relationship.toColumn;
            }
            
            const fromPos = tablePositions[fromTable];
            const toPos = tablePositions[toTable];
            
            if (fromPos && toPos) {
                // Calculate where arrows should be
                const connectionPoints = this.calculateEdgeConnectionPoints(fromPos, toPos);
                
                // Validate these points are actually on box edges
                const isValid = this.validateArrowTouchesEdge(connectionPoints, fromPos, toPos);
                validationResults.push({
                    relationship: `${fromTable} → ${toTable}`,
                    valid: isValid,
                    points: connectionPoints,
                    fromPos: fromPos,
                    toPos: toPos
                });
                
                if (!isValid) {
                    allValid = false;
                    console.error(`❌ Arrow ${fromTable} → ${toTable} NOT touching edges properly!`);
                }
            }
        });
        
        // Log validation results for debugging
        if (!allValid) {
            console.warn('🔍 ARROW VALIDATION FAILED:', validationResults);
        }
        
        return allValid;
    }
    
    /* 
    🎯 PRECISE MIDPOINT VALIDATION: Check if arrows are at exact midpoints
    */
    validateArrowTouchesEdge(connectionPoints, fromPos, toPos) {
        const { x1, y1, x2, y2 } = connectionPoints;
        
        // 🎯 Calculate expected midpoints for validation
        const fromMidpoints = {
            leftMid: { x: fromPos.x, y: fromPos.y + (fromPos.height / 2) },
            rightMid: { x: fromPos.x + fromPos.width, y: fromPos.y + (fromPos.height / 2) },
            topMid: { x: fromPos.x + (fromPos.width / 2), y: fromPos.y },
            bottomMid: { x: fromPos.x + (fromPos.width / 2), y: fromPos.y + fromPos.height }
        };
        
        const toMidpoints = {
            leftMid: { x: toPos.x, y: toPos.y + (toPos.height / 2) },
            rightMid: { x: toPos.x + toPos.width, y: toPos.y + (toPos.height / 2) },
            topMid: { x: toPos.x + (toPos.width / 2), y: toPos.y },
            bottomMid: { x: toPos.x + (toPos.width / 2), y: toPos.y + toPos.height }
        };
        
        // Check if FROM point is exactly at a midpoint
        const fromAtMidpoint = Object.values(fromMidpoints).some(mid => 
            Math.abs(mid.x - x1) < 1 && Math.abs(mid.y - y1) < 1
        );
        
        // Check if TO point is exactly at a midpoint  
        const toAtMidpoint = Object.values(toMidpoints).some(mid =>
            Math.abs(mid.x - x2) < 1 && Math.abs(mid.y - y2) < 1
        );
        
        if (!fromAtMidpoint) {
            console.error(`❌ FROM point (${x1},${y1}) not at box midpoint. Expected midpoints:`, fromMidpoints);
        }
        if (!toAtMidpoint) {
            console.error(`❌ TO point (${x2},${y2}) not at box midpoint. Expected midpoints:`, toMidpoints);
        }
        
        return fromAtMidpoint && toAtMidpoint;
    }

    /* 
    🎯 NEW CONCEPT: Drag and Drop for SVG Elements
    Learn how to make SVG elements draggable and update connections
    */
    makeDraggable(svg, tablePositions) {
        console.log('🎯 Setting up draggable tables...');
        
        let isDragging = false;
        let currentTable = null;
        let startX, startY;
        let originalTransform;
        
        // Get all draggable table groups
        const draggableTables = svg.querySelectorAll('.draggable-table');
        
        draggableTables.forEach(tableGroup => {
            // Mouse down - start dragging
            tableGroup.addEventListener('mousedown', (e) => {
                isDragging = true;
                currentTable = tableGroup;
                
                // Get mouse position relative to SVG
                const rect = svg.getBoundingClientRect();
                startX = e.clientX - rect.left;
                startY = e.clientY - rect.top;
                
                // 🎯 FIXED: Get current actual position, not transform
                const tableName = tableGroup.getAttribute('data-table-name');
                const currentPos = tablePositions[tableName];
                
                // Store current position as the starting point for this drag
                originalTransform = `translate(0,0)`; // Always start from 0,0 for transform
                
                // Change appearance during drag
                tableGroup.style.opacity = '0.8';
                
                // Prevent text selection
                e.preventDefault();
                
                console.log(`🎯 Started dragging ${tableName} from position:`, currentPos);
            });
        });
        
        // Mouse move - drag the table
        svg.addEventListener('mousemove', (e) => {
            if (!isDragging || !currentTable) return;
            
            // Calculate mouse delta from start position
            const rect = svg.getBoundingClientRect();
            const currentX = e.clientX - rect.left;
            const currentY = e.clientY - rect.top;
            
            let deltaX = currentX - startX;
            let deltaY = currentY - startY;
            
            const tableName = currentTable.getAttribute('data-table-name');
            
            // 🎯 FIXED: Use originalPositions as the starting point for this drag
            const dragStartPos = this.originalPositions[tableName];
            const tableWidth = dragStartPos.width;
            const tableHeight = dragStartPos.height;
            
            // Calculate the new absolute position from the drag start position
            let newAbsoluteX = dragStartPos.x + deltaX;
            let newAbsoluteY = dragStartPos.y + deltaY;
            
            // 🎯 BOUNDARY CONSTRAINTS: Keep table within SVG bounds
            const margin = 10;
            const maxX = this.svgBounds.width - tableWidth - margin;
            const maxY = this.svgBounds.height - tableHeight - margin;
            
            // Constrain to boundaries
            if (newAbsoluteX < margin) newAbsoluteX = margin;
            if (newAbsoluteY < margin) newAbsoluteY = margin;
            if (newAbsoluteX > maxX) newAbsoluteX = maxX;
            if (newAbsoluteY > maxY) newAbsoluteY = maxY;
            
            // Calculate the transform delta from the original position
            const transformDeltaX = newAbsoluteX - dragStartPos.x;
            const transformDeltaY = newAbsoluteY - dragStartPos.y;
            
            // 🎯 CONTENT FIX: Apply transform that keeps content contained
            const newTransform = `translate(${transformDeltaX}, ${transformDeltaY})`;
            currentTable.setAttribute('transform', newTransform);
            
            // 🎯 UPDATE: Store the new absolute position for arrow calculations
            tablePositions[tableName] = {
                x: newAbsoluteX,
                y: newAbsoluteY,
                width: tableWidth,
                height: tableHeight,
                centerX: newAbsoluteX + tableWidth / 2,
                centerY: newAbsoluteY + tableHeight / 2
            };
            
            // 🎯 REAL-TIME CONTENT CHECK: Ensure content stays in box during drag
            this.validateContentDuringDrag(currentTable, {
                x: newAbsoluteX,
                y: newAbsoluteY,
                width: tableWidth,
                height: tableHeight
            });
            
            // 🎯 AGGRESSIVE VALIDATION: Check every single arrow during drag
            this.aggressiveArrowValidation(svg, tablePositions);
            
            // 🎯 CRITICAL: Force immediate arrow recalculation during drag
            this.forceUpdateRelationships(svg, tablePositions);
        });
        
        // Mouse up - stop dragging
        svg.addEventListener('mouseup', () => {
            if (isDragging && currentTable) {
                const currentTableName = currentTable.getAttribute('data-table-name');
                const finalPosition = tablePositions[currentTableName];
                
                // 🎯 CRITICAL FIX: Update actual SVG element positions instead of removing transform
                this.updateSVGElementPositions(currentTable, finalPosition);
                
                // 🎯 Remove transform after updating positions
                currentTable.removeAttribute('transform');
                
                // Restore appearance
                currentTable.style.opacity = '1';
                
                // 🎯 CRITICAL: Update the originalPositions so next drag starts from correct position
                this.originalPositions[currentTableName] = {
                    x: finalPosition.x,
                    y: finalPosition.y,
                    width: finalPosition.width,
                    height: finalPosition.height
                };
                
                // 🎯 FINAL ARROW UPDATE: Ensure arrows are perfectly positioned
                this.forceUpdateRelationships(svg, tablePositions);
                
                console.log(`✅ Moved table: ${currentTableName} to final position:`, finalPosition);
            }
            
            isDragging = false;
            currentTable = null;
        });
        
        // Store original positions for reference
        this.originalPositions = { ...tablePositions };
    }

    /* 
    🎯 CRITICAL: Update actual SVG element positions
    This moves all child elements (rectangles, text) to their new positions
    ENSURES CONTENT STAYS INSIDE THE BOX
    */
    updateSVGElementPositions(tableGroup, newPosition) {
        const children = Array.from(tableGroup.children);
        
        // 🎯 CALCULATE ORIGINAL REFERENCE POSITIONS
        const originalMainRect = children[0]; // First rect is main table
        const originalX = parseFloat(originalMainRect.getAttribute('x'));
        const originalY = parseFloat(originalMainRect.getAttribute('y'));
        
        children.forEach((element, index) => {
            const tagName = element.tagName.toLowerCase();
            
            if (tagName === 'rect') {
                // 🎯 UPDATE RECTANGLE POSITIONS
                if (index === 0) {
                    // Main table rectangle
                    element.setAttribute('x', newPosition.x);
                    element.setAttribute('y', newPosition.y);
                } else if (index === 1) {
                    // Header rectangle - must align with main rectangle
                    element.setAttribute('x', newPosition.x);
                    element.setAttribute('y', newPosition.y);
                }
            } else if (tagName === 'text') {
                // 🎯 UPDATE TEXT POSITIONS - KEEP CONTENT INSIDE BOX
                const isTitle = element.getAttribute('text-anchor') === 'middle';
                
                if (isTitle) {
                    // 🎯 TITLE TEXT - Always centered in new position
                    element.setAttribute('x', newPosition.x + (newPosition.width / 2));
                    element.setAttribute('y', newPosition.y + 23); // Fixed offset for header
                } else {
                    // 🎯 COLUMN TEXT - Maintain relative position inside box
                    const originalTextY = parseFloat(element.getAttribute('y'));
                    const relativeOffsetY = originalTextY - originalY; // Distance from top of original box
                    
                    // Position text relative to new box position
                    element.setAttribute('x', newPosition.x + 8); // 8px margin from left edge
                    element.setAttribute('y', newPosition.y + relativeOffsetY); // Maintain relative Y position
                }
            }
        });
        
        // 🎯 VALIDATION: Ensure all content is within box boundaries
        this.validateContentWithinBox(tableGroup, newPosition);
    }
    
    /* 
    🎯 CONTENT VALIDATION: Ensure all text stays within box boundaries
    */
    validateContentWithinBox(tableGroup, boxPosition) {
        const children = Array.from(tableGroup.children);
        
        children.forEach((element) => {
            if (element.tagName.toLowerCase() === 'text') {
                const textX = parseFloat(element.getAttribute('x'));
                const textY = parseFloat(element.getAttribute('y'));
                
                // Check if text is outside box boundaries
                if (textX < boxPosition.x || textX > boxPosition.x + boxPosition.width ||
                    textY < boxPosition.y || textY > boxPosition.y + boxPosition.height) {
                    
                    console.warn('⚠️ Text element outside box boundaries:', {
                        text: element.textContent,
                        position: { x: textX, y: textY },
                        boxBounds: boxPosition
                    });
                }
            }
        });
    }
    
    /* 
    🎯 REAL-TIME CONTENT VALIDATION: Check content position during drag
    This ensures content doesn't escape the box boundaries during dragging
    */
    validateContentDuringDrag(tableGroup, expectedPosition) {
        // During drag, the transform is applied to the group
        // So we need to calculate where content WOULD be with the current transform
        const transform = tableGroup.getAttribute('transform');
        
        if (transform && transform.includes('translate')) {
            // Parse the transform values
            const translateMatch = transform.match(/translate\(([^)]+)\)/);
            if (translateMatch) {
                const [deltaX, deltaY] = translateMatch[1].split(',').map(val => parseFloat(val.trim()));
                
                // The content moves with the transform, so it should be contained
                // within the expected position bounds (which accounts for the transform)
                const children = Array.from(tableGroup.children);
                
                children.forEach((element) => {
                    if (element.tagName.toLowerCase() === 'text') {
                        const baseX = parseFloat(element.getAttribute('x'));
                        const baseY = parseFloat(element.getAttribute('y'));
                        
                        // Calculate where this text will be with the transform applied
                        const actualX = baseX + deltaX;
                        const actualY = baseY + deltaY;
                        
                        // Check if it's within the expected position bounds
                        const withinBounds = (
                            actualX >= expectedPosition.x &&
                            actualX <= expectedPosition.x + expectedPosition.width &&
                            actualY >= expectedPosition.y &&
                            actualY <= expectedPosition.y + expectedPosition.height
                        );
                        
                        if (!withinBounds) {
                            console.warn('⚠️ Content escaping box during drag:', {
                                text: element.textContent,
                                actualPosition: { x: actualX, y: actualY },
                                expectedBounds: expectedPosition,
                                transform: { deltaX, deltaY }
                            });
                        }
                    }
                });
            }
        }
    }

    /* 
    🎯 CONCEPT: Position Tracking
    Keep track of original positions for accurate dragging
    */
    getOriginalPosition(tableName) {
        return this.originalPositions[tableName] || { x: 0, y: 0 };
    }
    
    updateOriginalPosition(tableName, newPosition) {
        if (!this.originalPositions) this.originalPositions = {};
        this.originalPositions[tableName] = {
            x: newPosition.x,
            y: newPosition.y,
            width: newPosition.width,
            height: newPosition.height
        };
    }

    /* 
    🎯 CONCEPT: Real-time Line Updates
    Redraw relationship lines when tables are moved
    */
    updateRelationshipLines(svg, tablePositions) {
        // Remove existing relationship lines
        const existingRelationships = svg.querySelectorAll('.relationship');
        existingRelationships.forEach(rel => rel.remove());
        
        // Redraw all relationships with new positions
        this.drawRelationships(svg, tablePositions);
    }

    /* 
    🎯 AGGRESSIVE: Force Immediate Arrow Updates During Drag
    Called continuously during mouse move to ensure arrows stay accurate
    */
    forceUpdateRelationships(svg, tablePositions) {
        // Clear ALL existing relationships immediately
        const allRelationships = svg.querySelectorAll('.relationship');
        allRelationships.forEach(rel => {
            if (rel.parentNode) {
                rel.parentNode.removeChild(rel);
            }
        });
        
        // Force immediate redraw with current positions
        if (this.currentSchema && this.currentSchema.relationships) {
            this.currentSchema.relationships.forEach(relationship => {
                // Handle both old format (from/to) and new format (fromTable/toTable)
                let fromTable, fromColumn, toTable, toColumn;
                
                if (relationship.from && relationship.to) {
                    [fromTable, fromColumn] = relationship.from.split('.');
                    [toTable, toColumn] = relationship.to.split('.');
                } else {
                    fromTable = relationship.fromTable;
                    fromColumn = relationship.fromColumn;
                    toTable = relationship.toTable;
                    toColumn = relationship.toColumn;
                }
                
                const fromPos = tablePositions[fromTable];
                const toPos = tablePositions[toTable];
                
                if (fromPos && toPos) {
                    // Immediately draw the relationship with current positions
                    this.drawSingleRelationship(svg, fromPos, toPos, relationship);
                }
            });
        }
    }

    /* 
    🎯 NEW: Draw Single Relationship
    Optimized function to draw one relationship without full redraw
    */
    drawSingleRelationship(svg, fromPos, toPos, relationship) {
        // Create a group for this relationship
        const relationshipGroup = document.createElementNS('http://www.w3.org/2000/svg', 'g');
        relationshipGroup.setAttribute('class', 'relationship');
        
        // Calculate connection points with CURRENT positions
        const connectionPoints = this.calculateEdgeConnectionPoints(fromPos, toPos);
        const x1 = connectionPoints.x1;
        const y1 = connectionPoints.y1;
        const x2 = connectionPoints.x2;
        const y2 = connectionPoints.y2;
        
        // Create line
        const line = document.createElementNS('http://www.w3.org/2000/svg', 'line');
        line.setAttribute('x1', Math.round(x1));
        line.setAttribute('y1', Math.round(y1));
        line.setAttribute('x2', Math.round(x2));
        line.setAttribute('y2', Math.round(y2));
        line.setAttribute('stroke', '#06b6d4');
        line.setAttribute('stroke-width', '2');
        line.setAttribute('stroke-dasharray', '5,5');
        
        // Create arrow at destination with CURRENT angle
        const angle = Math.atan2(y2 - y1, x2 - x1) * (180 / Math.PI);
        const arrow = document.createElementNS('http://www.w3.org/2000/svg', 'polygon');
        arrow.setAttribute('points', '-8,-4 0,0 -8,4');
        arrow.setAttribute('fill', '#06b6d4');
        arrow.setAttribute('stroke', '#06b6d4');
        arrow.setAttribute('stroke-width', '1');
        arrow.setAttribute('transform', `translate(${x2}, ${y2}) rotate(${angle})`);
        
        // Add labels
        const labelX = (x1 + x2) / 2;
        const labelY = (y1 + y2) / 2;
        
        // Handle both old format (from/to) and new format (fromTable/toTable)
        let fromTable, fromColumn, toTable, toColumn;
        
        if (relationship.from && relationship.to) {
            [fromTable, fromColumn] = relationship.from.split('.');
            [toTable, toColumn] = relationship.to.split('.');
        } else {
            fromTable = relationship.fromTable;
            fromColumn = relationship.fromColumn;
            toTable = relationship.toTable;
            toColumn = relationship.toColumn;
        }
        
        const typeLabel = document.createElementNS('http://www.w3.org/2000/svg', 'text');
        typeLabel.setAttribute('x', labelX);
        typeLabel.setAttribute('y', labelY - 8);
        typeLabel.setAttribute('text-anchor', 'middle');
        typeLabel.setAttribute('fill', '#06b6d4');
        typeLabel.setAttribute('font-size', '10');
        typeLabel.setAttribute('font-weight', 'bold');
        typeLabel.textContent = relationship.type || 'one-to-many';
        
        const keyLabel = document.createElementNS('http://www.w3.org/2000/svg', 'text');
        keyLabel.setAttribute('x', labelX);
        keyLabel.setAttribute('y', labelY + 12);
        keyLabel.setAttribute('text-anchor', 'middle');
        keyLabel.setAttribute('fill', '#4f6b68');
        keyLabel.setAttribute('font-size', '9');
        keyLabel.setAttribute('font-style', 'italic');
        keyLabel.textContent = `${fromColumn} → ${toColumn}`;
        
        // Add background rectangles
        const typeText = relationship.type || 'one-to-many';
        const typeWidth = typeText.length * 6 + 8;
        const typeLabelBg = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
        typeLabelBg.setAttribute('x', labelX - typeWidth/2);
        typeLabelBg.setAttribute('y', labelY - 18);
        typeLabelBg.setAttribute('width', typeWidth);
        typeLabelBg.setAttribute('height', '14');
        typeLabelBg.setAttribute('fill', 'white');
        typeLabelBg.setAttribute('stroke', '#06b6d4');
        typeLabelBg.setAttribute('stroke-width', '1');
        typeLabelBg.setAttribute('rx', '3');
        
        const keyText = `${fromColumn} → ${toColumn}`;
        const keyWidth = keyText.length * 5 + 8;
        const keyLabelBg = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
        keyLabelBg.setAttribute('x', labelX - keyWidth/2);
        keyLabelBg.setAttribute('y', labelY + 4);
        keyLabelBg.setAttribute('width', keyWidth);
        keyLabelBg.setAttribute('height', '12');
        keyLabelBg.setAttribute('fill', '#f8fffb');
        keyLabelBg.setAttribute('stroke', '#4f6b68');
        keyLabelBg.setAttribute('stroke-width', '0.5');
        keyLabelBg.setAttribute('rx', '2');
        
        // Add elements to group
        relationshipGroup.appendChild(line);
        relationshipGroup.appendChild(typeLabelBg);
        relationshipGroup.appendChild(keyLabelBg);
        relationshipGroup.appendChild(typeLabel);
        relationshipGroup.appendChild(keyLabel);
        relationshipGroup.appendChild(arrow);
        
        // Add to SVG
        svg.appendChild(relationshipGroup);
    }



    /* 
    🎯 CONCEPT: Data Dictionary Generation
    Create detailed HTML tables showing all column information
    */
    generateDataDictionary() {
        console.log('📖 Creating data dictionary...');
        
        const container = document.getElementById('dictionaryContainer');
        
        // Create header
        const header = document.createElement('div');
        header.innerHTML = `
            <h3 style="margin-bottom: 1rem;">📊 Database: ${this.currentSchema.database}</h3>
            <p style="color: var(--muted); margin-bottom: 2rem;">
                Total Tables: ${this.currentSchema.tables.length} | 
                Total Columns: ${this.currentSchema.tables.reduce((sum, table) => sum + table.columns.length, 0)}
            </p>
        `;
        container.appendChild(header);
        
        // Create table for each database table
        this.currentSchema.tables.forEach(table => {
            const tableSection = document.createElement('div');
            tableSection.style.marginBottom = '2rem';
            
            tableSection.innerHTML = `
                <h4 style="color: var(--accent-2); margin-bottom: 1rem;">📋 Table: ${table.name}</h4>
                ${table.description ? `<p style="margin-bottom: 1rem; color: var(--muted);">${table.description}</p>` : ''}
                
                <div style="overflow-x: auto;">
                    <table style="width: 100%; border-collapse: collapse; border: 1px solid #e5e7eb;">
                        <thead>
                            <tr style="background: var(--accent); color: white;">
                                <th style="padding: 12px; text-align: left; border: 1px solid #e5e7eb;">Column Name</th>
                                <th style="padding: 12px; text-align: left; border: 1px solid #e5e7eb;">Data Type</th>
                                <th style="padding: 12px; text-align: left; border: 1px solid #e5e7eb;">Constraints</th>
                                <th style="padding: 12px; text-align: left; border: 1px solid #e5e7eb;">Description</th>
                            </tr>
                        </thead>
                        <tbody>
                            ${table.columns.map(column => `
                                <tr>
                                    <td style="padding: 10px; border: 1px solid #e5e7eb; font-weight: 600;">
                                        ${column.isPrimaryKey ? '🔑 ' : ''}${column.name}
                                    </td>
                                    <td style="padding: 10px; border: 1px solid #e5e7eb; font-family: monospace;">
                                        ${column.type}
                                    </td>
                                    <td style="padding: 10px; border: 1px solid #e5e7eb;">
                                        ${this.getConstraintsText(column)}
                                    </td>
                                    <td style="padding: 10px; border: 1px solid #e5e7eb;">
                                        ${column.description || '-'}
                                    </td>
                                </tr>
                            `).join('')}
                        </tbody>
                    </table>
                </div>
            `;
            
            container.appendChild(tableSection);
        });
    }

    /* 
    🎯 CONCEPT: Helper Functions
    Small utility functions to format data nicely
    */
    getConstraintsText(column) {
        const constraints = [];
        
        if (column.isPrimaryKey) constraints.push('PRIMARY KEY');
        if (column.isUnique) constraints.push('UNIQUE');
        if (column.isAutoIncrement) constraints.push('AUTO INCREMENT');
        if (!column.isNullable) constraints.push('NOT NULL');
        
        return constraints.length > 0 ? constraints.join(', ') : 'None';
    }

    // Sample JSON Data for Learning
    loadSampleData() {
        console.log('📋 Loading sample data...');
        
        const sampleSchema = {
            "database": "online_store",
            "description": "E-commerce database for online retail store",
            "tables": [
                {
                    "name": "customers",
                    "description": "Customer information and contact details",
                    "columns": [
                        {
                            "name": "customer_id",
                            "type": "INT",
                            "isPrimaryKey": true,
                            "isAutoIncrement": true,
                            "isNullable": false,
                            "description": "Unique customer identifier"
                        },
                        {
                            "name": "email",
                            "type": "VARCHAR(255)",
                            "isUnique": true,
                            "isNullable": false,
                            "description": "Customer email address for login"
                        },
                        {
                            "name": "first_name",
                            "type": "VARCHAR(100)",
                            "isNullable": false,
                            "description": "Customer first name"
                        },
                        {
                            "name": "last_name",
                            "type": "VARCHAR(100)",
                            "isNullable": false,
                            "description": "Customer last name"
                        },
                        {
                            "name": "created_at",
                            "type": "DATETIME",
                            "isNullable": false,
                            "description": "Account creation timestamp"
                        }
                    ]
                },
                {
                    "name": "orders",
                    "description": "Customer orders and order details",
                    "columns": [
                        {
                            "name": "order_id",
                            "type": "INT",
                            "isPrimaryKey": true,
                            "isAutoIncrement": true,
                            "isNullable": false,
                            "description": "Unique order identifier"
                        },
                        {
                            "name": "customer_id",
                            "type": "INT",
                            "isNullable": false,
                            "description": "Reference to customer who placed the order"
                        },
                        {
                            "name": "order_total",
                            "type": "DECIMAL(10,2)",
                            "isNullable": false,
                            "description": "Total amount of the order"
                        },
                        {
                            "name": "order_status",
                            "type": "ENUM('pending', 'processing', 'shipped', 'delivered')",
                            "isNullable": false,
                            "description": "Current status of the order"
                        },
                        {
                            "name": "created_at",
                            "type": "DATETIME",
                            "isNullable": false,
                            "description": "Order creation timestamp"
                        }
                    ]
                }
            ],
            "relationships": [
                {
                    "from": "customers.customer_id",
                    "to": "orders.customer_id",
                    "type": "one-to-many",
                    "description": "Each customer can have multiple orders"
                }
            ]
        };
        
        // Put it in the textarea
        document.getElementById('jsonInput').value = JSON.stringify(sampleSchema, null, 2);
        this.showMessage('Sample data loaded! Click "Generate Dictionary" to see it in action.', 'success');
    }

    clearInput() {
        document.getElementById('jsonInput').value = '';
        document.getElementById('fileStatus').textContent = 'No file selected';
        this.showMessage('Input cleared', 'success');
    }

    // Show success/error messages to guide the user
    showMessage(message, type) {
        const messageContainer = document.getElementById('validationMessages');
        messageContainer.textContent = message;
        messageContainer.className = `validation-messages ${type}`;

        messageContainer.style.display = 'block';

        // Auto-hide messages
        setTimeout(() => {
            messageContainer.style.display = 'none';
        }, 2000);
    }

    /* 
    🎯 CONCEPT: Export Functionality
    Save the generated documentation
    */
    exportAsHTML() {
        if (!this.currentSchema) {
            this.showMessage('Generate a dictionary first', 'error');
            return;
        }
        
        const htmlContent = this.generateHTMLExport();
        this.downloadFile(htmlContent, `${this.currentSchema.database}_dictionary.html`, 'text/html');
    }

    exportAsPDF() {
        if (!this.currentSchema) {
            this.showMessage('Generate a dictionary first', 'error');
            return;
        }
        
        try {
            // 🎯 PURE HTML/CSS/JS: Create print-optimized content
            const printContent = this.generatePrintableHTML();
            
            // Create a new window for printing
            const printWindow = window.open('', '_blank', 'width=1200,height=800,scrollbars=yes');
            
            if (!printWindow) {
                this.showMessage('Please allow popups to export PDF', 'error');
                return;
            }
            
            // Write content and auto-trigger print dialog
            printWindow.document.write(printContent);
            printWindow.document.close();
            
            // Wait for content to render, then print
            printWindow.onload = () => {
                setTimeout(() => {
                    printWindow.focus();
                    printWindow.print();
                    
                    // Close after user finishes printing
                    printWindow.onafterprint = () => {
                        setTimeout(() => printWindow.close(), 1000);
                    };
                }, 800);
            };
            
            this.showMessage('🖨️ Print dialog opened. Choose "Save as PDF" in your browser!', 'success');
            
        } catch (error) {
            console.error('PDF export error:', error);
            this.showMessage('Error generating PDF export. Try HTML export instead.', 'error');
        }
    }

    generatePrintableHTML() {
        const diagramHTML = document.getElementById('diagramContainer').innerHTML;
        const dictionaryHTML = document.getElementById('dictionaryContainer').innerHTML;
        
        return `
<!DOCTYPE html>
<html>
<head>
    <title>Data Dictionary - ${this.currentSchema.database}</title>
    <meta charset="utf-8">
    <style>
        @page {
            margin: 1in;
            size: A4;
        }
        
        body { 
            font-family: Arial, sans-serif; 
            margin: 0;
            padding: 20px;
            line-height: 1.4;
            font-size: 12px;
        }
        
        h1 { 
            color: #2dd4bf; 
            border-bottom: 2px solid #2dd4bf; 
            padding-bottom: 10px;
            font-size: 24px;
            margin-top: 0;
        }
        
        h2 { 
            color: #06b6d4; 
            font-size: 18px;
            margin-top: 30px;
            margin-bottom: 15px;
        }
        
        h3 { 
            color: #0891b2; 
            font-size: 14px;
            margin-top: 20px;
            margin-bottom: 10px;
        }
        
        table { 
            border-collapse: collapse; 
            width: 100%; 
            margin: 10px 0;
            font-size: 11px;
        }
        
        th, td { 
            border: 1px solid #ccc; 
            padding: 6px 8px; 
            text-align: left; 
        }
        
        th { 
            background-color: #f0fdfa; 
            font-weight: bold;
            color: #0f766e;
        }
        
        .table-description {
            margin: 10px 0;
            font-style: italic;
            color: #666;
        }
        
        .diagram-section {
            page-break-inside: avoid;
            margin: 20px 0;
        }
        
        .dictionary-section {
            page-break-before: always;
        }
        
        /* Hide draggable elements and interactions for print */
        .draggable-table {
            position: static !important;
            transform: none !important;
            cursor: default !important;
        }
        
        .relationship-line {
            stroke: #2dd4bf !important;
            stroke-width: 2 !important;
        }
        
        svg {
            max-width: 100%;
            height: auto;
        }
        
        @media print {
            body { font-size: 10px; }
            h1 { font-size: 20px; }
            h2 { font-size: 16px; }
            h3 { font-size: 12px; }
            
            .diagram-section {
                break-inside: avoid;
            }
            
            .dictionary-section {
                break-before: page;
            }
        }
    </style>
</head>
<body>
    <h1>Database Documentation: ${this.currentSchema.database}</h1>
    <p><strong>Generated:</strong> ${new Date().toLocaleString()}</p>
    <p><strong>Description:</strong> ${this.currentSchema.description}</p>
    
    <div class="diagram-section">
        <h2>Entity Relationship Diagram</h2>
        ${diagramHTML}
    </div>
    
    <div class="dictionary-section">
        <h2>Data Dictionary</h2>
        ${dictionaryHTML}
    </div>
    
    <script>
        // Clean up any interactive elements for print
        document.querySelectorAll('.draggable-table').forEach(table => {
            table.style.position = 'static';
            table.style.transform = 'none';
        });
        
        // Auto-print when ready
        window.onload = () => {
            setTimeout(() => window.print(), 100);
        };
    </script>
</body>
</html>`;
    }

    generateHTMLExport() {
        const diagramHTML = document.getElementById('diagramContainer').innerHTML;
        const dictionaryHTML = document.getElementById('dictionaryContainer').innerHTML;
        
        return `
<!DOCTYPE html>
<html>
<head>
    <title>Data Dictionary - ${this.currentSchema.database}</title>
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; }
        h1, h2, h3 { color: #2dd4bf; }
        table { border-collapse: collapse; width: 100%; margin-bottom: 2rem; }
        th, td { border: 1px solid #ddd; padding: 8px; text-align: left; }
        th { background-color: #2dd4bf; color: white; }
        .constraints { font-size: 0.9em; color: #666; }
    </style>
</head>
<body>
    <h1>📊 Database Data Dictionary</h1>
    <h2>Database: ${this.currentSchema.database}</h2>
    <p>Generated on: ${new Date().toLocaleString()}</p>
    
    <h2>📈 Entity Relationship Diagram</h2>
    ${diagramHTML}
    
    <h2>📖 Table Details</h2>
    ${dictionaryHTML}
    
    <footer style="margin-top: 2rem; padding-top: 1rem; border-top: 1px solid #ddd; color: #666;">
        Generated by Data Dictionary Tool
    </footer>
</body>
</html>`;
    }

    downloadFile(content, filename, mimeType) {
        const blob = new Blob([content], { type: mimeType });
        const url = URL.createObjectURL(blob);
        
        const link = document.createElement('a');
        link.href = url;
        link.download = filename;
        link.click();
        
        URL.revokeObjectURL(url);
        this.showMessage(`Downloaded: ${filename}`, 'success');
    }
}

// 🚀 Start the application when page loads
document.addEventListener('DOMContentLoaded', () => {
    console.log('🏗️ Initializing Data Dictionary Generator...');
    window.dataDictionary = new DataDictionaryGenerator();
});
