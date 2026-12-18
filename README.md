# FoodBridge Platform

A food redistribution platform connecting restaurants with NGOs to reduce food waste and fight hunger.

## Screenshots

**Home page**

![FoodBridge home page](docs/screenshots/home.png)

<table>
  <tr>
    <th>Restaurant dashboard</th>
    <th>NGO dashboard</th>
  </tr>
  <tr>
    <td><img src="docs/screenshots/restaurant-dashboard.png" alt="Restaurant dashboard showing submitted food and matches" width="400"></td>
    <td><img src="docs/screenshots/ngo-dashboard.png" alt="NGO dashboard showing available food and matches" width="400"></td>
  </tr>
</table>

*Dashboards shown with demo data: a restaurant ("Spice Garden") submits food, an NGO ("Helping Hands") requests food, and the matching algorithm allocates it by location and earliest expiry.*

## Features

- **User Authentication**: Role-based authentication system for restaurants and NGOs with separate user databases
- **Real-time Notifications**: Instant updates on matches and allocations
- **Priority-based Matching**: Food items sorted by expiry time (min-heap priority queue)
- **Location-based Matching**: Efficient geographic matching using hash map
- **Data Persistence**: All data automatically saved to separate text files
- **Web Frontend**: Modern, responsive web interface with role-specific dashboards
- **Session Management**: Secure session-based authentication with cookies
- **Separate User Files**: Restaurant and NGO users stored in separate files for better organization

## Project Structure

```
srcnw/
├── src/                           # C source code
│   ├── main.c                    # Main application
│   ├── auth.c/h                  # Authentication system
│   ├── notifications.c/h         # Notification system
│   ├── priority_queue.c/h        # Priority queue for food items
│   ├── hashmap.c/h               # Location-based matching
│   ├── queue.c/h                 # NGO request queue
│   └── linkedlist.c/h            # Food inventory
├── templates/                    # HTML templates
│   ├── home.html                 # Landing page
│   ├── dashboard.html            # General dashboard
│   ├── restaurant-dashboard.html # Restaurant dashboard
│   └── ngo-dashboard.html        # NGO dashboard
├── static/                       # Frontend assets
│   ├── css/                      # Stylesheets
│   │   ├── style.css            # Main styles
│   │   └── home.css             # Home page styles
│   └── js/                       # JavaScript files
│       ├── dashboard.js          # General dashboard logic
│       ├── restaurant-dashboard.js # Restaurant dashboard logic
│       └── ngo-dashboard.js      # NGO dashboard logic
├── data/                         # Data files (created at runtime)
│   ├── restaurant_users.txt      # Restaurant user accounts
│   ├── ngo_users.txt             # NGO user accounts
│   ├── inventory.txt             # Food inventory items
│   ├── food_items.txt            # Food items in priority queue
│   ├── ngo_requests.txt          # NGO food requests
│   └── matches.txt               # Match records
└── server.py                     # Python web server
```

## Setup Instructions

### Prerequisites

- C compiler (GCC, Clang, or MSVC)
  - **Windows**: Install MinGW or use Visual Studio
  - **Mac**: Install Xcode Command Line Tools: `xcode-select --install`
  - **Linux**: Usually pre-installed, or install via `sudo apt-get install build-essential` (Ubuntu/Debian)
- Python 3.x (for web server)

### Compilation

#### Using Makefile (Recommended)

```bash
# Build executable
make

# Or build both Unix and Windows versions
make all

# Build and run server
make build-run

# See all available commands
make help
```

#### Manual Compilation

**Windows:**
```bash
# Compile the C backend
gcc -o foodbridge.exe src/main.c src/auth.c src/notifications.c src/priority_queue.c src/hashmap.c src/queue.c src/linkedlist.c -std=c11
```

**Mac/Linux:**
```bash
# Compile the C backend
gcc -o foodbridge src/main.c src/auth.c src/notifications.c src/priority_queue.c src/hashmap.c src/queue.c src/linkedlist.c -std=c11
```

### Running the Application

#### Quick Start (Recommended)

**Windows:**
```bash
# Double-click start.bat or run:
start.bat
```

**Mac/Linux:**
```bash
# Make script executable (first time only):
chmod +x start.sh

# Run the startup script:
./start.sh
```

**Using Makefile (All Platforms):**
```bash
# Build and run server
make build-run

# Or just run server
make run
```

The startup script will:
- Check Python installation
- Compile C backend (optional)
- Start the web server
- Display available URLs

#### Manual Start

1. **Start the Web Server**:
   ```bash
   python server.py
   ```
   The server will start on `http://localhost:8080`
   - On first run, existing `users.txt` will be automatically migrated to separate files

2. **Run the C Backend** (optional, for CLI operations):
   ```bash
   # On Mac/Linux:
   ./foodbridge
   
   # On Windows:
   foodbridge.exe
   ```

3. **Access the Web Interface**:
   - Home page: `http://localhost:8080/`
   - General Dashboard: `http://localhost:8080/dashboard`
   - Restaurant Dashboard: `http://localhost:8080/restaurant-dashboard`
   - NGO Dashboard: `http://localhost:8080/ngo-dashboard`

## Usage

### Web Interface

#### Restaurant Users:
1. Navigate to Restaurant Dashboard
2. Register/Login with restaurant credentials
3. Submit food items with details:
   - Food type
   - Quantity
   - Location
   - Expiry hours
4. View your inventory and matches
5. Track food donations and allocations

#### NGO Users:
1. Navigate to NGO Dashboard
2. Register/Login with NGO credentials
3. Submit food requests:
   - Food type needed
   - Quantity needed
   - Location
   - Priority level
4. View available food items
5. Run matching algorithm to find matches
6. View matched food allocations

### Data Files

All data is automatically saved to the `data/` directory:

- `restaurant_users.txt`: Restaurant user accounts and authentication data
- `ngo_users.txt`: NGO user accounts and authentication data
- `inventory.txt`: Food inventory items (food_id|restaurant_name|food_type|available_quantity|original_quantity|status)
- `food_items.txt`: Food items in priority queue (restaurant_name|food_type|quantity|expiry_time|location|id)
- `ngo_requests.txt`: NGO food requests (ngo_name|food_type_requested|quantity_needed|location|priority_level|request_id)
- `matches.txt`: Match records (food_id|restaurant_name|food_type|ngo_name|quantity|location|status|match_time)

## API Endpoints

### Authentication Endpoints
- `GET /api/auth/session` - Get current session information
- `POST /api/auth/register` - Register new user (Restaurant or NGO)
- `POST /api/auth/login` - Login user (validates user type matches dashboard)
- `POST /api/auth/logout` - Logout current user

### General Endpoints
- `GET /api/stats` - Get system statistics (meals saved, people served, restaurants, NGOs)
- `GET /api/inventory` - Get all food inventory
- `GET /api/matches` - Get all matches
- `POST /api/matching/run` - Run matching algorithm

### Restaurant-Specific Endpoints
- `GET /api/restaurant/stats` - Get restaurant-specific statistics
- `GET /api/restaurant/inventory` - Get restaurant's inventory (filtered by authenticated user)
- `GET /api/restaurant/matches` - Get restaurant's matches (filtered by authenticated user)
- `POST /api/restaurant/submit` - Submit food item (requires authentication)

### NGO-Specific Endpoints
- `GET /api/ngo/stats` - Get NGO-specific statistics
- `GET /api/ngo/available-food` - Get available food items for NGO
- `GET /api/ngo/matches` - Get NGO's matches (filtered by authenticated user)
- `POST /api/ngo/request` - Submit food request (requires authentication)

## Authentication System

### User Types
- **Type 1**: Restaurant users
- **Type 2**: NGO users
- **Type 3**: Admin users (future use)

### Security Features
- Password hashing using djb2 algorithm
- Session-based authentication with cookies
- Role-based access control
- User type validation on login
- Separate user databases for restaurants and NGOs

### Registration
- Username must be unique across all user types
- All fields required (username, password, email, organization name, location)
- User type automatically set based on dashboard (Restaurant or NGO)

### Login
- Validates user type matches dashboard type
- Restaurant users can only login to Restaurant Dashboard
- NGO users can only login to NGO Dashboard
- Session created on successful login

## Matching Algorithm

The matching algorithm works as follows:

1. **Priority Queue**: Food items sorted by expiry time (earliest first)
2. **Location Matching**: Matches food and requests in same location
3. **Quantity Matching**:
   - Full match: Food quantity ≥ request quantity
   - Partial match: Food quantity < request quantity (remaining request re-queued)
4. **Inventory Update**: Updates available quantities after matching
5. **Match Recording**: Saves all matches to `matches.txt`

## Development

### Adding New Features

1. **Backend (C)**: Add functions in appropriate `.c` files
2. **Frontend (HTML/CSS/JS)**: Update templates and static files
3. **API**: Add endpoints in `server.py`

### File Format

Data files use pipe-delimited format:
```
# Header comment
# Format: field1|field2|field3|...
field1_value|field2_value|field3_value|...
```

### Data Migration

On server startup, if `data/users.txt` exists, it will be automatically migrated:
- Restaurant users (type 1) → `data/restaurant_users.txt`
- NGO users (type 2) → `data/ngo_users.txt`
- Admin users (type 3) → `data/users.txt` (or backed up if none)

## Technical Details

### Data Structures
- **Priority Queue (Min-Heap)**: O(log n) insert/extract for food items
- **Hash Map**: O(1) average case for location-based lookups
- **Queue (FIFO)**: O(1) for NGO request processing
- **Linked List**: O(n) search, O(1) insert for inventory

### Backend Architecture
- C-based core logic for data structures and algorithms
- Python web server for HTTP handling and API endpoints
- File-based persistence (text files)
- Session management in Python server

## Team

- Tanya Maheshwari
- Kriti
- Shefali Yadav
- Priyanshu Choudhary

## License

This project is part of an academic assignment.
