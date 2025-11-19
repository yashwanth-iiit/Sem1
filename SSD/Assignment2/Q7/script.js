// 🎳 Three.js Bowling Game Implementation - 3 Rounds
class BowlingGame {
    constructor() {
        // Game state - Modified for 3 rounds
        this.gameStarted = false;
        this.currentFrame = 1;
        this.currentBall = 1;
        this.totalScore = 0;
        this.frameScores = [];
        this.pinsKnocked = [];
        this.isRolling = false;
        this.maxFrames = 3; // Only 3 rounds
        
        // Ball placement system
        this.ballPlacementMode = false;
        this.initialBallX = 0; // Starting X position of ball
        
        // Initialize frame tracking for 3 frames with proper bowling scoring
        for (let i = 0; i < this.maxFrames; i++) {
            this.frameScores.push({ 
                ball1: null, 
                ball2: null, 
                ball3: null, // Extra ball for strikes/spares
                total: 0,
                isStrike: false,
                isSpare: false,
                ballsRemaining: 2
            });
            this.pinsKnocked.push([]);
        }

        // Three.js components
              document.getElementById('gameStatus').textContent = "Round 1 - Ready to bowl!"; this.scene = null;
        this.camera = null;
        this.renderer = null;
        this.ball = null;
        this.pins = [];
        this.lane = null;
        this.originalCameraPosition = null;

        // Physics
        this.ballVelocity = { x: 0, y: 0, z: 0 };
        this.gravity = -0.01;
        this.friction = 0.98;
        this.ballRadius = 0.15;
        this.laneWidth = 2;
        this.laneLength = 20;
        this.inGutter = false;
        this.hasHitPins = false; // Track if any pins were hit during this roll
        
        // Pin physics
        this.pinVelocities = [];
        this.pinRadius = 0.08;
        this.pinFriction = 0.95;

        this.init();
    }

    init() {
        this.createScene();
        this.createLane();
        this.createPins();
        this.createBall();
        this.createAimLine();
        this.setupLights();
        this.setupEventListeners();
        this.animate();
        this.updateUI();
    }

    createScene() {
        // Scene setup
        this.scene = new THREE.Scene();
        this.scene.background = new THREE.Color(0x001122);

        // Camera setup - positioned to show entire lane
        this.camera = new THREE.PerspectiveCamera(
            60, 
            window.innerWidth / (window.innerHeight - 120), 
            0.1, 
            1000
        );
        this.camera.position.set(0, 8, -12); // Higher and further back to see whole lane
        this.camera.lookAt(0, 0, 8); // Look toward middle of lane
        this.originalCameraPosition = this.camera.position.clone();

        // Renderer setup
        const canvas = document.getElementById('canvas');
        this.renderer = new THREE.WebGLRenderer({ 
            canvas: canvas,
            antialias: true 
        });
        this.renderer.setSize(window.innerWidth, window.innerHeight - 120); // Account for controls
        this.renderer.shadowMap.enabled = true;
        this.renderer.shadowMap.type = THREE.PCFSoftShadowMap;
    }

    createLane() {
        // Main lane
        const laneGeometry = new THREE.BoxGeometry(this.laneWidth, 0.1, this.laneLength);
        const laneMaterial = new THREE.MeshLambertMaterial({ 
            color: 0xDEB887,
            transparent: true,
            opacity: 0.9 
        });
        this.lane = new THREE.Mesh(laneGeometry, laneMaterial);
        this.lane.position.set(0, 0, this.laneLength / 2 - 2);
        this.lane.receiveShadow = true;
        this.scene.add(this.lane);

        // Lane markings
        for (let i = 0; i < 10; i++) {
            const markGeometry = new THREE.RingGeometry(0.05, 0.1, 8);
            const markMaterial = new THREE.MeshBasicMaterial({ color: 0x333333 });
            const mark = new THREE.Mesh(markGeometry, markMaterial);
            mark.position.set(0, 0.06, i * 1.5);
            mark.rotation.x = -Math.PI / 2;
            this.scene.add(mark);
        }

        // Left gutter
        const gutterGeometry = new THREE.BoxGeometry(0.3, 0.05, this.laneLength);
        const gutterMaterial = new THREE.MeshLambertMaterial({ color: 0x2F2F2F });
        
        const leftGutter = new THREE.Mesh(gutterGeometry, gutterMaterial);
        leftGutter.position.set(-this.laneWidth / 2 - 0.15, -0.025, this.laneLength / 2 - 2);
        this.scene.add(leftGutter);

        const rightGutter = new THREE.Mesh(gutterGeometry, gutterMaterial);
        rightGutter.position.set(this.laneWidth / 2 + 0.15, -0.025, this.laneLength / 2 - 2);
        this.scene.add(rightGutter);

        // Pin deck
        const deckGeometry = new THREE.BoxGeometry(2, 0.1, 2);
        const deckMaterial = new THREE.MeshLambertMaterial({ color: 0xF5F5DC });
        const deck = new THREE.Mesh(deckGeometry, deckMaterial);
        deck.position.set(0, 0, 15);
        deck.receiveShadow = true;
        this.scene.add(deck);
    }

    createPins() {
        this.pins = [];
        
        // Pin positions (very tight spacing - all pins fall with center strike)
        const pinPositions = [
            [0, 0],           // Pin 1 (head pin)
            [-0.12, 0.22],    // Pin 2 - very close
            [0.12, 0.22],     // Pin 3 - very close
            [-0.24, 0.44],    // Pin 4 - very close
            [0, 0.44],        // Pin 5 - very close
            [0.24, 0.44],     // Pin 6 - very close
            [-0.36, 0.66],    // Pin 7 - very close
            [-0.12, 0.66],    // Pin 8 - very close
            [0.12, 0.66],     // Pin 9 - very close
            [0.36, 0.66]      // Pin 10 - very close
        ];

        pinPositions.forEach((pos, index) => {
            const pin = this.createPin();
            pin.position.set(pos[0], 0.5, 15 + pos[1]);
            pin.userData = { 
                id: index + 1, 
                isKnocked: false,
                isFalling: false,
                fallSpeed: 0,
                fallDirection: { x: 0, z: 0 },
                originalPosition: { x: pos[0], y: 0.5, z: 15 + pos[1] }
            };
            this.pins.push(pin);
            this.scene.add(pin);
            
            // Initialize pin velocity
            this.pinVelocities.push({ x: 0, y: 0, z: 0 });
        });
    }

    createPin() {
        const group = new THREE.Group();

        // Realistic bowling pin shape
        // Bottom section (wider base)
        const bottomGeometry = new THREE.CylinderGeometry(0.07, 0.09, 0.2, 12);
        const pinMaterial = new THREE.MeshPhongMaterial({ 
            color: 0xFAFAFA,
            shininess: 80 
        });
        const bottom = new THREE.Mesh(bottomGeometry, pinMaterial);
        bottom.position.y = 0.1;
        bottom.castShadow = true;
        bottom.receiveShadow = true;

        // Middle section (tapering)
        const middleGeometry = new THREE.CylinderGeometry(0.05, 0.07, 0.15, 12);
        const middle = new THREE.Mesh(middleGeometry, pinMaterial);
        middle.position.y = 0.275;
        middle.castShadow = true;

        // Upper section (neck)
        const upperGeometry = new THREE.CylinderGeometry(0.035, 0.05, 0.08, 12);
        const upper = new THREE.Mesh(upperGeometry, pinMaterial);
        upper.position.y = 0.39;
        upper.castShadow = true;

        // Head section
        const headGeometry = new THREE.SphereGeometry(0.04, 12, 8);
        const head = new THREE.Mesh(headGeometry, pinMaterial);
        head.position.y = 0.45;
        head.castShadow = true;

        // Red stripes (more realistic)
        const stripeGeometry = new THREE.TorusGeometry(0.06, 0.008, 8, 16);
        const stripeMaterial = new THREE.MeshBasicMaterial({ color: 0xCC0000 });
        
        const stripe1 = new THREE.Mesh(stripeGeometry, stripeMaterial);
        stripe1.position.y = 0.15;
        stripe1.rotation.x = Math.PI / 2;
        
        const stripe2 = new THREE.Mesh(stripeGeometry, stripeMaterial);
        stripe2.position.y = 0.25;
        stripe2.rotation.x = Math.PI / 2;

        group.add(bottom);
        group.add(middle);
        group.add(upper);
        group.add(head);
        group.add(stripe1);
        group.add(stripe2);

        return group;
    }

    createAimLine() {
        // Create a subtle aim line to show ball's straight path
        const lineGeometry = new THREE.BufferGeometry().setFromPoints([
            new THREE.Vector3(0, 0.06, -8),
            new THREE.Vector3(0, 0.06, 18)
        ]);
        const lineMaterial = new THREE.LineBasicMaterial({ 
            color: 0x00ff88, 
            transparent: true, 
            opacity: 0.3,
            linewidth: 2
        });
        this.aimLine = new THREE.Line(lineGeometry, lineMaterial);
        this.aimLine.visible = false; // Initially hidden
        this.scene.add(this.aimLine);
    }

    updateAimLine() {
        if (this.aimLine && !this.isRolling) {
            // Update aim line position to match ball position
            const lineGeometry = new THREE.BufferGeometry().setFromPoints([
                new THREE.Vector3(this.initialBallX, 0.06, -8),
                new THREE.Vector3(this.initialBallX, 0.06, 18)
            ]);
            this.aimLine.geometry.dispose();
            this.aimLine.geometry = lineGeometry;
            this.aimLine.visible = this.gameStarted;
        }
    }

    createBall() {
        const ballGeometry = new THREE.SphereGeometry(this.ballRadius, 16, 16);
        const ballMaterial = new THREE.MeshPhongMaterial({ 
            color: 0x000080,
            shininess: 100,
            specular: 0x111111 
        });
        this.ball = new THREE.Mesh(ballGeometry, ballMaterial);
        this.ball.position.set(0, this.ballRadius + 0.05, -8);
        this.ball.castShadow = true;
        this.scene.add(this.ball);

        // Ball finger holes
        for (let i = 0; i < 3; i++) {
            const holeGeometry = new THREE.SphereGeometry(0.02, 8, 8);
            const holeMaterial = new THREE.MeshBasicMaterial({ color: 0x000000 });
            const hole = new THREE.Mesh(holeGeometry, holeMaterial);
            const angle = (i * Math.PI * 2) / 3;
            hole.position.set(
                Math.cos(angle) * 0.08,
                Math.sin(angle) * 0.08,
                0.1
            );
            this.ball.add(hole);
        }
    }

    resetBallPosition() {
        // Reset ball to starting position at the lane start
        this.ball.position.set(this.initialBallX, this.ballRadius + 0.05, -8);
        this.ball.rotation.set(0, 0, 0);
        
        // Clear any velocities
        this.ballVelocity = { x: 0, y: 0, z: 0 };
        this.ballSpin = 0;
        
        // Reset visual effects
        this.ball.material.emissive.setHex(0x000000);
        
        // Update aim line
        this.updateAimLine();
        
        console.log(`🔄 Ball reset to starting position: X=${this.initialBallX.toFixed(2)}, Z=-8`);
    }

    setupLights() {
        // Ambient light
        const ambientLight = new THREE.AmbientLight(0x404040, 0.6);
        this.scene.add(ambientLight);

        // Directional light (main lighting)
        const directionalLight = new THREE.DirectionalLight(0xffffff, 1);
        directionalLight.position.set(0, 10, 5);
        directionalLight.target.position.set(0, 0, 10);
        directionalLight.castShadow = true;
        directionalLight.shadow.mapSize.width = 2048;
        directionalLight.shadow.mapSize.height = 2048;
        directionalLight.shadow.camera.near = 0.5;
        directionalLight.shadow.camera.far = 50;
        directionalLight.shadow.camera.left = -10;
        directionalLight.shadow.camera.right = 10;
        directionalLight.shadow.camera.top = 10;
        directionalLight.shadow.camera.bottom = -10;
        this.scene.add(directionalLight);

        // Spot lights over pins
        const spotLight = new THREE.SpotLight(0xffffff, 0.8, 30, Math.PI / 6, 0.1, 1);
        spotLight.position.set(0, 8, 15);
        spotLight.target.position.set(0, 0, 15);
        spotLight.castShadow = true;
        this.scene.add(spotLight);

        // Lane lighting
        for (let i = 0; i < 5; i++) {
            const laneLight = new THREE.PointLight(0xffffcc, 0.3, 10);
            laneLight.position.set(0, 3, i * 4 - 6);
            this.scene.add(laneLight);
        }
    }

    setupEventListeners() {
        // Power slider
        const powerSlider = document.getElementById('powerSlider');
        const powerValue = document.getElementById('powerValue');
        
        if (powerSlider && powerValue) {
            powerSlider.addEventListener('input', (e) => {
                const power = e.target.value;
                powerValue.textContent = power;
                console.log(`Power set to: ${power}%`);
            });
            console.log('Power slider initialized successfully');
        } else {
            console.error('Power slider elements not found!');
        }

        // Spin slider
        const spinSlider = document.getElementById('spinSlider');
        const spinValue = document.getElementById('spinValue');
        
        if (spinSlider && spinValue) {
            spinSlider.addEventListener('input', (e) => {
                const spin = parseInt(e.target.value);
                let spinText = '';
                let className = '';
                
                if (spin < -15) {
                    spinText = 'HEAVY LEFT';
                    className = 'direction-left';
                } else if (spin < -5) {
                    spinText = 'LEFT HOOK';
                    className = 'direction-left';
                } else if (spin > 15) {
                    spinText = 'HEAVY RIGHT';
                    className = 'direction-right';
                } else if (spin > 5) {
                    spinText = 'RIGHT HOOK';
                    className = 'direction-right';
                } else {
                    spinText = 'NONE';
                    className = 'direction-center';
                }
                
                spinValue.textContent = spinText;
                spinValue.className = `direction-indicator ${className}`;
                console.log(`Spin set to: ${spin} (${spinText})`);
            });
            console.log('Spin slider initialized successfully');
        } else {
            console.error('Spin slider elements not found!');
        }

        // Ball position slider for initial placement
        const ballPositionSlider = document.getElementById('ballPositionSlider');
        const ballPositionValue = document.getElementById('ballPositionValue');
        
        ballPositionSlider.addEventListener('input', (e) => {
            if (!this.isRolling && this.gameStarted) {
                // Fix direction: negative values = left, positive = right
                const position = -parseFloat(e.target.value); // Invert the value
                this.initialBallX = position;
                
                // Update ball position in real-time with smooth animation
                this.ball.position.x = position;
                
                // Update aim line to show ball's path
                this.updateAimLine();
                
                // Add visual feedback - make ball glow when positioning and slightly bounce
                this.ball.material.emissive.setHex(0x111144);
                this.ball.position.y = this.ballRadius + 0.05 + Math.sin(Date.now() * 0.01) * 0.02;
                
                // Update display (corrected directions)
                let positionText = '';
                if (position > 0.3) {
                    positionText = 'FAR LEFT';
                } else if (position > 0.1) {
                    positionText = 'LEFT';
                } else if (position < -0.3) {
                    positionText = 'FAR RIGHT';
                } else if (position < -0.1) {
                    positionText = 'RIGHT';
                } else {
                    positionText = 'CENTER';
                }
                
                ballPositionValue.textContent = positionText;
                console.log(`Ball positioned at X: ${position.toFixed(2)} (${positionText})`);
            }
        });



        // Window resize
        window.addEventListener('resize', () => {
            this.camera.aspect = window.innerWidth / (window.innerHeight - 120);
            this.camera.updateProjectionMatrix();
            this.renderer.setSize(window.innerWidth, window.innerHeight - 120);
        });

        // Keyboard controls (optional)
        document.addEventListener('keydown', (event) => {
            if (event.code === 'Space' && !this.isRolling) {
                this.rollBall();
            }
        });
    }

    rollBall() {
        if (this.isRolling || !this.gameStarted) return;

        this.isRolling = true;
        document.getElementById('rollBtn').disabled = true;

        // Reset ball visual effects and tracking
        this.ball.material.emissive.setHex(0x000000);
        this.ball.position.y = this.ballRadius + 0.05;
        this.hasHitPins = false; // Reset pin hit tracking for new roll

        // Get power and spin from sliders
        const powerSliderElement = document.getElementById('powerSlider');
        const spinSliderElement = document.getElementById('spinSlider');
        const power = powerSliderElement ? (powerSliderElement.value / 100) : 0.5;
        const spin = spinSliderElement ? parseInt(spinSliderElement.value) : 0;
        
        console.log(`🎳 ROLLING BALL:`);
        console.log(`   Power: ${(power * 100).toFixed(0)}% (${power.toFixed(2)})`);
        console.log(`   Ball Position: ${this.initialBallX.toFixed(2)} (${this.initialBallX > 0.3 ? 'FAR LEFT' : this.initialBallX > 0.1 ? 'LEFT' : this.initialBallX < -0.3 ? 'FAR RIGHT' : this.initialBallX < -0.1 ? 'RIGHT' : 'CENTER'})`);
        console.log(`   Spin: ${spin} (${spin < -15 ? 'HEAVY LEFT' : spin < -5 ? 'LEFT HOOK' : spin > 15 ? 'HEAVY RIGHT' : spin > 5 ? 'RIGHT HOOK' : 'NONE'})`);
        console.log(`   Strike Conditions: Center position (±0.1) + 70%+ power + minimal spin`);
        
        // Store spin for physics calculation
        this.ballSpin = spin / 100; // Convert to decimal
        
        // Ball starts straight but spin will affect it during roll
        this.ballVelocity = {
            x: 0, // No initial horizontal velocity - spin affects this during roll
            y: 0,
            z: power * 1.2 // Forward velocity
        };

        // Keep ball at its positioned X coordinate, reset Y and Z
        this.ball.position.set(this.initialBallX, this.ballRadius + 0.05, -8);
        this.ball.rotation.set(0, 0, 0);
        
        // Reset gutter state
        this.inGutter = false;

        // Start camera follow
        this.followBall = true;

        // Update UI
        const powerPercent = (power * 100).toFixed(0);
        const positionText = this.initialBallX < -0.1 ? 'LEFT' : this.initialBallX > 0.1 ? 'RIGHT' : 'CENTER';
        document.getElementById('gameStatus').textContent = 
            `Frame ${this.currentFrame} - Ball ${this.currentBall} | Power: ${powerPercent}% | Position: ${positionText}`;
    }

    updatePhysics() {
        if (!this.isRolling) return;

        // Apply gravity
        this.ballVelocity.y += this.gravity;

        // Apply spin effect gradually as ball travels
        if (this.ballSpin !== undefined && this.ballSpin !== 0) {
            // Spin effect increases with distance traveled
            const distanceTraveled = this.ball.position.z + 5; // Start from -5
            const spinMultiplier = Math.min(distanceTraveled / 15, 1); // Max effect at 15 units
            const spinForce = -this.ballSpin * spinMultiplier * 0.002; // Inverted spin direction
            this.ballVelocity.x += spinForce;
        }

        // Update ball position
        this.ball.position.x += this.ballVelocity.x;
        this.ball.position.y += this.ballVelocity.y;
        this.ball.position.z += this.ballVelocity.z;

        // Ball rotation based on movement and spin
        this.ball.rotation.x += this.ballVelocity.z * 0.1;
        this.ball.rotation.z -= this.ballVelocity.x * 0.1;
        if (this.ballSpin !== undefined && this.ballSpin !== 0) {
            this.ball.rotation.y -= this.ballSpin * 0.05; // Inverted visual spin rotation
        }

        // Ground collision
        if (this.ball.position.y <= this.ballRadius + 0.05) {
            this.ball.position.y = this.ballRadius + 0.05;
            this.ballVelocity.y = Math.abs(this.ballVelocity.y) * -0.3; // Bounce with energy loss
        }

        // Gutter detection and handling
        if (Math.abs(this.ball.position.x) > this.laneWidth / 2) {
            // Ball is in the gutter - follow gutter path
            if (!this.inGutter) {
                this.inGutter = true;
                console.log("Ball entered gutter!");
                
                // Only show gutter ball warning if no pins were hit
                if (!this.hasHitPins) {
                    document.getElementById('gameStatus').textContent = "⚠️ GUTTER BALL! ⚠️";
                    document.getElementById('gameStatus').className = 'gutter-warning';
                } else {
                    console.log("Ball in gutter but pins were hit - not counting as gutter ball");
                }
            }
            
            // Keep ball in gutter lane (don't bounce back to main lane)
            this.ball.position.x = Math.sign(this.ball.position.x) * (this.laneWidth / 2 + 0.15);
            
            // Reduce horizontal velocity but maintain forward momentum
            this.ballVelocity.x *= 0.8;
            this.ballVelocity.z *= 0.95; // Slight reduction in forward speed
            
            // Ball continues down the gutter, can't hit pins
            if (this.ball.position.z > 18) {
                // Only count as gutter ball if no pins were hit
                this.endRoll(!this.hasHitPins);
            }
        }

        // Apply friction
        this.ballVelocity.x *= this.friction;
        this.ballVelocity.z *= this.friction;

        // Pin collision detection - only when ball is moving and NOT in gutter
        if (!this.inGutter && (Math.abs(this.ballVelocity.x) > 0.01 || Math.abs(this.ballVelocity.z) > 0.01)) {
            this.checkPinCollisions();
        }
        
        // Update pin physics
        this.updatePinPhysics();

        // Camera follow
        if (this.followBall && this.ball.position.z > -5) {
            const targetPosition = new THREE.Vector3(
                this.ball.position.x,
                this.ball.position.y + 2,
                this.ball.position.z - 3
            );
            this.camera.position.lerp(targetPosition, 0.05);
            this.camera.lookAt(this.ball.position);
        }

        // Debug ball position
        if (this.ball.position.z > 10 && this.ball.position.z < 16) {
            console.log(`Ball near pins - Position: (${this.ball.position.x.toFixed(2)}, ${this.ball.position.z.toFixed(2)}), Velocity: (${this.ballVelocity.x.toFixed(2)}, ${this.ballVelocity.z.toFixed(2)})`);
        }

        // Check if ball stopped or reached end
        if (this.ball.position.z > 18 || 
            (Math.abs(this.ballVelocity.x) < 0.01 && 
             Math.abs(this.ballVelocity.z) < 0.01 && 
             this.ball.position.z > 5)) {
            this.endRoll(false);
        }
    }

    checkPinCollisions() {
        const ballSpeed = Math.sqrt(
            this.ballVelocity.x * this.ballVelocity.x + 
            this.ballVelocity.z * this.ballVelocity.z
        );
        
        // Check all pins for collisions in ball's path
        const hitPins = [];
        
        this.pins.forEach((pin, pinIndex) => {
            if (pin.userData.isKnocked) return;

            // Calculate distance between ball center and pin center
            const dx = this.ball.position.x - pin.position.x;
            const dy = this.ball.position.y - pin.position.y;
            const dz = this.ball.position.z - pin.position.z;
            const distance = Math.sqrt(dx * dx + dy * dy + dz * dz);
            
            // Large collision threshold to hit multiple pins easily
            const collisionThreshold = this.ballRadius + 0.3;
            
            if (distance < collisionThreshold) {
                console.log(`Pin ${pin.userData.id} hit by ball! Distance: ${distance.toFixed(3)}, Speed: ${ballSpeed.toFixed(3)}`);
                
                // Calculate collision direction (from ball to pin)
                const collisionDirection = new THREE.Vector3(
                    pin.position.x - this.ball.position.x,
                    0,
                    pin.position.z - this.ball.position.z
                ).normalize();
                
                hitPins.push({
                    pin: pin,
                    pinIndex: pinIndex,
                    direction: collisionDirection,
                    force: ballSpeed,
                    distance: distance
                });
            }
        });
        
        // Process all hit pins
        if (hitPins.length > 0) {
            console.log(`Ball hit ${hitPins.length} pins simultaneously`);
            this.hasHitPins = true; // Mark that pins were hit this roll
            
            hitPins.forEach(hitData => {
                // Knock down pin with full ball force
                this.knockPinWithPhysics(hitData.pin, hitData.direction, Math.max(0.3, hitData.force));
                
                // Give pin velocity for chain reactions
                this.pinVelocities[hitData.pinIndex].x = hitData.direction.x * hitData.force * 0.6;
                this.pinVelocities[hitData.pinIndex].z = hitData.direction.z * hitData.force * 0.6;
            });
            
            // Ball continues forward with minimal deflection (no bouncing back)
            // Only slight deflection to sides, ball keeps going forward
            const avgDeflection = hitPins.reduce((total, hitData) => {
                total.x += hitData.direction.x * 0.05; // Much smaller deflection
                return total;
            }, { x: 0 });
            
            this.ballVelocity.x += avgDeflection.x / hitPins.length;
            // Don't change Z velocity - ball keeps going forward
            
            // Minimal energy loss - ball continues with momentum
            this.ballVelocity.x *= 0.95; // Very slight energy loss
            this.ballVelocity.z *= 0.95;
        }
    }

    updatePinPhysics() {
        this.pins.forEach((pin, pinIndex) => {
            if (pin.userData.isKnocked) return;

            const pinVel = this.pinVelocities[pinIndex];
            
            // Apply pin velocity (from ball or other pins)
            if (Math.abs(pinVel.x) > 0.01 || Math.abs(pinVel.z) > 0.01) {
                pin.position.x += pinVel.x;
                pin.position.z += pinVel.z;
                
                // Apply friction to pin movement
                pinVel.x *= this.pinFriction;
                pinVel.z *= this.pinFriction;
                
                // Check if moving pin hits other pins
                this.checkPinToPinCollisions(pin, pinIndex);
                
                // Pin falls if moving with any significant velocity
                const pinSpeed = Math.sqrt(pinVel.x * pinVel.x + pinVel.z * pinVel.z);
                if (pinSpeed > 0.015) { // Much lower threshold for pin falling
                    if (!pin.userData.isFalling) {
                        console.log(`Pin ${pin.userData.id} falling from movement, speed: ${pinSpeed.toFixed(3)}`);
                        this.knockPinWithPhysics(pin, 
                            new THREE.Vector3(pinVel.x, 0, pinVel.z).normalize(), 
                            pinSpeed
                        );
                    }
                }
            }
        });
    }

    checkPinToPinCollisions(movingPin, movingPinIndex) {
        const movingPinSpeed = Math.sqrt(
            this.pinVelocities[movingPinIndex].x * this.pinVelocities[movingPinIndex].x +
            this.pinVelocities[movingPinIndex].z * this.pinVelocities[movingPinIndex].z
        );
        
        // Impact threshold - much lower for easier pin falling
        const impactThreshold = 0.02;
        
        this.pins.forEach((otherPin, otherPinIndex) => {
            if (otherPinIndex === movingPinIndex || otherPin.userData.isKnocked) return;

            const distance = movingPin.position.distanceTo(otherPin.position);
            
            // Very tight collision radius for very close pins
            if (distance < 0.12) { // Pin-to-pin collision - very sensitive for tight formation
                console.log(`Pin ${movingPin.userData.id} hits Pin ${otherPin.userData.id}, speed: ${movingPinSpeed.toFixed(3)}, distance: ${distance.toFixed(3)}`);
                
                // Calculate collision direction
                const collisionDirection = new THREE.Vector3()
                    .subVectors(otherPin.position, movingPin.position)
                    .normalize();
                
                // Transfer momentum based on impact force
                const momentumTransfer = movingPinSpeed * 0.6;
                this.pinVelocities[otherPinIndex].x += collisionDirection.x * momentumTransfer;
                this.pinVelocities[otherPinIndex].z += collisionDirection.z * momentumTransfer;
                
                // Reduce moving pin's velocity (conservation of momentum)
                this.pinVelocities[movingPinIndex].x *= 0.5;
                this.pinVelocities[movingPinIndex].z *= 0.5;
                
                // Make the hit pin fall if impact is above threshold
                if (movingPinSpeed > impactThreshold) {
                    console.log(`Pin ${otherPin.userData.id} knocked down by Pin ${movingPin.userData.id} (impact: ${movingPinSpeed.toFixed(3)} > ${impactThreshold})`);
                    this.knockPinWithPhysics(otherPin, collisionDirection, movingPinSpeed * 0.7);
                }
                
                // Separate pins to prevent overlap (adjusted for tighter spacing)
                const separation = 0.18 - distance;
                if (separation > 0) {
                    movingPin.position.x -= collisionDirection.x * separation * 0.5;
                    movingPin.position.z -= collisionDirection.z * separation * 0.5;
                    otherPin.position.x += collisionDirection.x * separation * 0.5;
                    otherPin.position.z += collisionDirection.z * separation * 0.5;
                }
            }
        });
    }

    knockPinWithPhysics(pin, direction, force) {
        if (pin.userData.isKnocked) return;

        console.log(`💥 Knocking pin ${pin.userData.id} with force ${force.toFixed(2)}`);
        
        // Immediately mark pin as knocked for scoring
        pin.userData.isKnocked = true;
        pin.userData.isFalling = true;
        
        // Calculate fall speed based on force - make it more dramatic
        const fallSpeed = Math.min(0.18, Math.max(0.10, force * 0.12));
        
        // Give the pin some velocity for potential chain reactions
        const pinIndex = this.pins.indexOf(pin);
        if (pinIndex >= 0) {
            this.pinVelocities[pinIndex].x = direction.x * force * 0.4;
            this.pinVelocities[pinIndex].z = direction.z * force * 0.4;
        }
        
        // Enhanced fall direction - can fall in any direction (360 degrees)
        const baseAngle = Math.atan2(direction.z, direction.x);
        const randomVariation = (Math.random() - 0.5) * Math.PI; // Add up to ±90° variation
        const finalAngle = baseAngle + randomVariation;
        
        const fallDirectionX = Math.cos(finalAngle) * (0.3 + Math.random() * 0.4);
        const fallDirectionZ = Math.sin(finalAngle) * (0.3 + Math.random() * 0.4);
        
        // Store fall direction for consistent animation
        pin.userData.fallDirectionX = fallDirectionX;
        pin.userData.fallDirectionZ = fallDirectionZ;
        
        // Immediate visual feedback - start falling animation
        let fallProgress = 0;
        const maxFallRotation = Math.PI / 2;
        
        const animateFall = () => {
            if (fallProgress < maxFallRotation) {
                fallProgress += fallSpeed;
                
                // Multi-directional fall animation
                const progressRatio = fallProgress / maxFallRotation;
                
                // Primary rotation based on fall direction
                pin.rotation.x = Math.cos(Math.atan2(pin.userData.fallDirectionZ, pin.userData.fallDirectionX)) * fallProgress;
                pin.rotation.z = Math.sin(Math.atan2(pin.userData.fallDirectionZ, pin.userData.fallDirectionX)) * fallProgress;
                
                // Y rotation for spinning effect
                pin.rotation.y += (Math.random() - 0.5) * 0.1;
                
                // Lower pin as it falls
                pin.position.y = pin.userData.originalPosition.y - progressRatio * 0.45;
                
                // Move pin in fall direction with decreasing speed
                const moveSpeed = 0.03 * (1 - progressRatio * 0.5);
                pin.position.x += pin.userData.fallDirectionX * moveSpeed;
                pin.position.z += pin.userData.fallDirectionZ * moveSpeed;
                
                requestAnimationFrame(animateFall);
            } else {
                // Pin has fully fallen - final position
                pin.rotation.x = Math.cos(Math.atan2(pin.userData.fallDirectionZ, pin.userData.fallDirectionX)) * maxFallRotation;
                pin.rotation.z = Math.sin(Math.atan2(pin.userData.fallDirectionZ, pin.userData.fallDirectionX)) * maxFallRotation;
                pin.userData.isFalling = false;
                pin.userData.standing = false;
            }
        };
        
        animateFall();

        // Add to knocked pins for current frame
        if (!this.pinsKnocked[this.currentFrame - 1]) {
            this.pinsKnocked[this.currentFrame - 1] = [];
        }
        
        // Only add if not already added
        if (!this.pinsKnocked[this.currentFrame - 1].includes(pin.userData.id)) {
            this.pinsKnocked[this.currentFrame - 1].push(pin.userData.id);
            console.log(`✅ Pin ${pin.userData.id} added to knocked pins. Total: ${this.pinsKnocked[this.currentFrame - 1].length}/10`);
        }

        // Update UI immediately
        this.updateUI();
        
        // Trigger chain reaction check after a short delay
        setTimeout(() => {
            this.checkAllPinStability();
        }, 100);
    }
    
    checkAllPinStability() {
        // Enhanced pin-to-pin collision and chain reaction system
        const activeCollisions = [];
        
        this.pins.forEach((pin, pinIndex) => {
            if (pin.userData.isKnocked) return;
            
            // Check collisions with all other pins (both moving and fallen)
            this.pins.forEach((otherPin, otherIndex) => {
                if (otherIndex === pinIndex) return;
                
                const distance = pin.position.distanceTo(otherPin.position);
                const collisionThreshold = 0.18; // Collision distance
                
                if (distance < collisionThreshold) {
                    // Calculate force based on other pin's velocity and proximity
                    let force = 0;
                    let fallDirection = new THREE.Vector3();
                    
                    if (otherPin.userData.isKnocked || otherPin.userData.isFalling) {
                        // Force from fallen/falling pin
                        force = Math.max(0.05, (collisionThreshold - distance) * 0.3);
                        
                        // Direction away from the fallen pin
                        fallDirection.copy(pin.position).sub(otherPin.position).normalize();
                        
                        // Add some randomness for more natural falling
                        fallDirection.x += (Math.random() - 0.5) * 0.5;
                        fallDirection.z += (Math.random() - 0.5) * 0.5;
                        fallDirection.normalize();
                    } else if (this.pinVelocities[otherIndex]) {
                        // Force from moving pin
                        const otherSpeed = Math.sqrt(
                            this.pinVelocities[otherIndex].x * this.pinVelocities[otherIndex].x +
                            this.pinVelocities[otherIndex].z * this.pinVelocities[otherIndex].z
                        );
                        
                        if (otherSpeed > 0.02) {
                            force = otherSpeed * 0.5;
                            fallDirection.copy(this.pinVelocities[otherIndex]).normalize();
                        }
                    }
                    
                    if (force > 0.03) {
                        activeCollisions.push({
                            pin: pin,
                            force: force,
                            direction: fallDirection,
                            causePin: otherPin.userData.id
                        });
                    }
                }
            });
        });
        
        // Process all collisions
        activeCollisions.forEach(collision => {
            if (!collision.pin.userData.isKnocked && !collision.pin.userData.isFalling) {
                console.log(`💥 Pin ${collision.pin.userData.id} knocked by pin ${collision.causePin} (force: ${collision.force.toFixed(3)})`);
                this.knockPinWithPhysics(collision.pin, collision.direction, collision.force);
            }
        });
        
        // Continue chain reaction checks for a few iterations
        if (activeCollisions.length > 0) {
            setTimeout(() => this.checkAllPinStability(), 150);
        }
    }

    endRoll(isGutter) {
        this.isRolling = false;
        this.followBall = false;
        
        // Reset camera with smooth transition
        const resetCamera = () => {
            this.camera.position.lerp(this.originalCameraPosition, 0.1);
            this.camera.lookAt(0, 0, 5);
            
            if (this.camera.position.distanceTo(this.originalCameraPosition) > 0.1) {
                requestAnimationFrame(resetCamera);
            }
        };
        setTimeout(resetCamera, 1000);

        // Calculate pins knocked this roll
        const pinsKnockedThisFrame = this.pinsKnocked[this.currentFrame - 1] || [];
        const currentFrameScore = this.frameScores[this.currentFrame - 1];

        // Update frame score based on current ball and frame state
        if (this.currentBall === 1) {
            currentFrameScore.ball1 = pinsKnockedThisFrame.length;
        } else if (this.currentBall === 2) {
            if (currentFrameScore.isStrike) {
                // This is bonus ball 1 after strike
                currentFrameScore.ball2 = pinsKnockedThisFrame.length;
            } else {
                // This is regular second ball
                const pinsKnockedThisBall = pinsKnockedThisFrame.length - (currentFrameScore.ball1 || 0);
                currentFrameScore.ball2 = pinsKnockedThisBall;
            }
        } else if (this.currentBall === 3) {
            // This is bonus ball (after strike or spare)
            currentFrameScore.ball3 = pinsKnockedThisFrame.length;
        }

        // Handle gutter ball - ZERO points awarded
        if (isGutter) {
            const currentFrameScore = this.frameScores[this.currentFrame - 1];
            if (this.currentBall === 1) {
                currentFrameScore.ball1 = 0;
            } else if (this.currentBall === 2) {
                currentFrameScore.ball2 = 0;
            } else if (this.currentBall === 3) {
                currentFrameScore.ball3 = 0;
            }
            document.getElementById('gameStatus').textContent = "💀 GUTTER BALL - 0 POINTS! 💀";
            document.getElementById('gameStatus').className = 'gutter-warning';
        } else {
            // Reset status styling if not gutter
            document.getElementById('gameStatus').className = '';
        }

        // Calculate score and determine next action
        setTimeout(() => {
            this.calculateScore();
            this.nextBall();
        }, 2000);
    }

    calculateScore() {
        this.totalScore = 0;
        
        // Proper bowling scoring with strikes and spares
        for (let frame = 0; frame < this.maxFrames; frame++) {
            const frameScore = this.frameScores[frame];
            let frameTotal = 0;

            const ball1 = frameScore.ball1 || 0;
            const ball2 = frameScore.ball2 || 0;
            const ball3 = frameScore.ball3 || 0;

            if (frameScore.isStrike) {
                // Strike: 10 + next 2 balls
                frameTotal = 10 + ball2 + ball3;
                console.log(`Frame ${frame + 1} STRIKE: 10 + ${ball2} + ${ball3} = ${frameTotal}`);
            } else if (frameScore.isSpare) {
                // Spare: 10 + next 1 ball
                frameTotal = 10 + ball3;
                console.log(`Frame ${frame + 1} SPARE: 10 + ${ball3} = ${frameTotal}`);
            } else {
                // Regular scoring
                frameTotal = ball1 + ball2;
                console.log(`Frame ${frame + 1} Regular: ${ball1} + ${ball2} = ${frameTotal}`);
            }

            frameScore.total = frameTotal;
            this.totalScore += frameTotal;
        }

        this.updateScoreDisplay();
    }

    nextBall() {
        const currentFrameScore = this.frameScores[this.currentFrame - 1];
        const pinsKnockedThisFrame = this.pinsKnocked[this.currentFrame - 1]?.length || 0;

        // Check if strike (all pins knocked on first ball)
        if (this.currentBall === 1 && pinsKnockedThisFrame === 10) {
            currentFrameScore.isStrike = true;
            currentFrameScore.ballsRemaining = 2; // Gets 2 more balls
            document.getElementById('gameStatus').textContent = "STRIKE! 🎯⚡ - 2 Bonus Balls!";
            document.getElementById('gameStatus').className = 'strike-animation';
            
            // Reset pins for bonus balls
            this.resetPins();
            this.resetBallPosition(); // Reset ball to starting position
            this.currentBall = 2; // Next ball is bonus ball 1
            document.getElementById('rollBtn').disabled = false;
            this.updateUI();
            return;
        }

        // Check if spare (all pins knocked in two balls)
        if (this.currentBall === 2 && pinsKnockedThisFrame === 10 && !currentFrameScore.isStrike) {
            currentFrameScore.isSpare = true;
            currentFrameScore.ballsRemaining = 1; // Gets 1 more ball
            document.getElementById('gameStatus').textContent = "SPARE! 🎳✨ - 1 Bonus Ball!";
            document.getElementById('gameStatus').className = 'spare-animation';
            
            // Reset pins for bonus ball
            this.resetPins();
            this.resetBallPosition(); // Reset ball to starting position
            this.currentBall = 3; // Next ball is bonus ball
            document.getElementById('rollBtn').disabled = false;
            this.updateUI();
            return;
        }

        // Handle bonus balls after strike
        if (currentFrameScore.isStrike && this.currentBall < 4) {
            if (this.currentBall === 3) {
                // Finished bonus balls after strike
                this.nextFrame();
                return;
            } else {
                // Continue with bonus balls
                this.resetBallPosition(); // Reset ball to starting position
                this.currentBall++;
                document.getElementById('rollBtn').disabled = false;
                this.updateUI();
                return;
            }
        }

        // Handle bonus ball after spare
        if (currentFrameScore.isSpare && this.currentBall === 3) {
            // Finished bonus ball after spare
            this.nextFrame();
            return;
        }

        // Regular progression
        if (this.currentBall < 2) {
            this.resetBallPosition(); // Reset ball to starting position
            this.currentBall++;
            document.getElementById('rollBtn').disabled = false;
        } else {
            this.nextFrame();
        }

        this.updateUI();
    }

    nextFrame() {
        this.currentFrame++;
        this.currentBall = 1;
        
        // End game after 3 frames
        if (this.currentFrame > this.maxFrames) {
            this.endGame();
            return;
        }
        
        this.resetPins();
        this.resetBallPosition(); // Reset ball to starting position for new frame
        document.getElementById('rollBtn').disabled = false;
        document.getElementById('gameStatus').textContent = `Round ${this.currentFrame} - Ready to bowl!`;
        document.getElementById('gameStatus').className = '';
        
        this.updateUI();
    }

    resetPins() {
        this.pins.forEach((pin, index) => {
            pin.userData.isKnocked = false;
            pin.userData.isFalling = false;
            pin.userData.fallSpeed = 0;
            pin.userData.fallDirection = { x: 0, z: 0 };
            pin.position.copy(pin.userData.originalPosition);
            pin.rotation.set(0, 0, 0);
            
            // Reset pin velocity
            this.pinVelocities[index] = { x: 0, y: 0, z: 0 };
        });
    }

    endGame() {
        this.gameStarted = false;
        let message = `🎮 3 ROUNDS COMPLETE! Final Score: ${this.totalScore}`;
        
        // Adjusted scoring thresholds for 3-round game
        if (this.totalScore >= 60) {
            message = "🏆 AMAZING! Perfect 3-round game! 🏆";
        } else if (this.totalScore >= 45) {
            message = `🌟 EXCELLENT! ${this.totalScore} points in 3 rounds! 🌟`;
        } else if (this.totalScore >= 30) {
            message = `👏 Great job! ${this.totalScore} points! 👏`;
        } else if (this.totalScore >= 15) {
            message = `😊 Good effort! ${this.totalScore} points! 😊`;
        } else {
            message = `📈 Keep practicing! ${this.totalScore} points 📈`;
        }
        
        document.getElementById('gameStatus').textContent = message;
        document.getElementById('gameStatus').className = '';
        document.getElementById('rollBtn').disabled = true;
    }

    updateUI() {
        // Only show frame/ball info if game is still active (within 3 frames)
        if (this.gameStarted && this.currentFrame <= this.maxFrames) {
            document.getElementById('currentFrame').textContent = this.currentFrame;
            document.getElementById('currentBall').textContent = this.currentBall;
            const pinsRemaining = 10 - (this.pinsKnocked[this.currentFrame - 1]?.length || 0);
            document.getElementById('pinsRemaining').textContent = pinsRemaining;
        } else if (!this.gameStarted || this.currentFrame > this.maxFrames) {
            // Game ended - show final stats
            document.getElementById('currentFrame').textContent = '3';
            document.getElementById('currentBall').textContent = '-';
            document.getElementById('pinsRemaining').textContent = '-';
        }
        
        document.getElementById('totalScore').textContent = this.totalScore;
    }

    updateScoreDisplay() {
        const framesDiv = document.getElementById('frames');
        framesDiv.innerHTML = '';

        // Display only the 3 rounds
        this.frameScores.forEach((frame, index) => {
            const frameDiv = document.createElement('div');
            frameDiv.className = 'score-frame';
            if (index === this.currentFrame - 1) {
                frameDiv.className += ' current-frame';
            }

            let display = '';
            // Simple display for 3-round game
            if (frame.ball1 === 10) {
                display = 'X';
            } else if (frame.ball1 !== null && frame.ball2 !== null && frame.ball1 + frame.ball2 === 10) {
                display = `${frame.ball1}/`;
            } else {
                display = `${frame.ball1 || '-'}${frame.ball2 !== null ? (frame.ball2 || '-') : ''}`;
            }

            frameDiv.innerHTML = `R${index + 1}<br>${display}<br>${frame.total || ''}`;
            framesDiv.appendChild(frameDiv);
        });
    }

    animate() {
        requestAnimationFrame(() => this.animate());
        
        this.updatePhysics();
        this.updateAimLine();
        this.renderer.render(this.scene, this.camera);
    }
}

// Global game instance
let game;

// Game control functions
function startGame() {
    game = new BowlingGame();
    game.gameStarted = true;
    game.resetBallPosition(); // Ensure ball starts at proper position
    game.updateUI();
    
    // Ensure sliders are properly set
    const powerSlider = document.getElementById('powerSlider');
    const powerValue = document.getElementById('powerValue');
    if (powerSlider && powerValue) {
        powerSlider.value = 50;
        powerValue.textContent = '50';
    }
    
    document.getElementById('gameStatus').textContent = "Frame 1 - Ready to bowl!";
}

function rollBall() {
    if (game) {
        game.rollBall();
    }
}

function resetGame() {
    if (game) {
        // Reset all game state for 3-round game
        game.currentFrame = 1;
        game.currentBall = 1;
        game.totalScore = 0;
        game.gameStarted = true;
        game.isRolling = false;
        
        // Reset scores for 3 rounds
        for (let i = 0; i < game.maxFrames; i++) {
            game.frameScores[i] = { 
                ball1: null, 
                ball2: null, 
                ball3: null, 
                total: 0,
                isStrike: false,
                isSpare: false,
                ballsRemaining: 2
            };
            game.pinsKnocked[i] = [];
        }
        
        // Reset ball position using the dedicated function
        game.initialBallX = 0;
        game.resetBallPosition();
        game.inGutter = false;
        
        // Reset camera
        game.camera.position.copy(game.originalCameraPosition);
        game.camera.lookAt(0, 0, 5);
        
        // Reset pins
        game.resetPins();
        
        // Reset UI
        game.updateUI();
        game.updateScoreDisplay();
        document.getElementById('gameStatus').textContent = "New 3-Round Game! Round 1 - Ready to bowl!";
        document.getElementById('gameStatus').className = '';
        document.getElementById('rollBtn').disabled = false;
        
        // Reset sliders
        document.getElementById('ballPositionSlider').value = 0;
        document.getElementById('ballPositionValue').textContent = 'CENTER';
        document.getElementById('ballPositionValue').className = 'direction-indicator direction-center';
        document.getElementById('powerSlider').value = 50;
        document.getElementById('powerValue').textContent = '50';
    }
}

// Initialize on page load
window.addEventListener('load', () => {
    console.log('🎳 Bowling Game Loaded! Starting automatically...');
    startGame(); // Auto-start the game
});
