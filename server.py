#!/usr/bin/env python3
"""
FoodBridge Web Server
Simple HTTP server to serve the frontend and provide API endpoints
"""

from http.server import HTTPServer, BaseHTTPRequestHandler
import json
import os
import urllib.parse
import subprocess
import time
import hashlib
import secrets

PORT = 8080

# Simple session management (in-memory)
# In production, use proper session storage (Redis, database, etc.)
sessions = {}  # {session_id: {username, user_type, organization_name, location}}

def hash_password(password):
    """Simple password hashing (djb2 algorithm - matches C implementation)
    Note: unsigned long can be 32-bit or 64-bit depending on platform.
    We calculate with natural Python int, then mask to 64-bit (most common for modern systems)
    and format as 16 hex digits to match C sprintf %016lx format"""
    hash_val = 5381
    for c in password:
        hash_val = ((hash_val << 5) + hash_val) + ord(c)
    # Mask to 64-bit unsigned (matches 64-bit unsigned long on most modern systems)
    hash_val = hash_val & 0xFFFFFFFFFFFFFFFF
    second_hash = (hash_val * 31) & 0xFFFFFFFFFFFFFFFF
    # Format as 16 hex digits each (padded with zeros) to match C sprintf %016lx
    return f"{hash_val:016x}{second_hash:016x}"

def create_session(username, user_type, organization_name, location):
    """Create a new session and return session ID"""
    session_id = secrets.token_urlsafe(32)
    sessions[session_id] = {
        'username': username,
        'user_type': user_type,
        'organization_name': organization_name,
        'location': location,
        'created_at': time.time()
    }
    return session_id

def get_session(session_id):
    """Get session data by session ID"""
    return sessions.get(session_id)

def delete_session(session_id):
    """Delete a session"""
    if session_id in sessions:
        del sessions[session_id]

class FoodBridgeHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        """Handle GET requests"""
        path = urllib.parse.urlparse(self.path).path
        
        # Serve static files
        if path.startswith('/static/'):
            self.serve_static_file(path)
            return
        
        # Serve HTML templates
        if path == '/' or path == '/home':
            self.serve_template('templates/home.html')
        elif path == '/dashboard':
            self.serve_template('templates/dashboard.html')
        elif path == '/restaurant-dashboard':
            self.serve_template('templates/restaurant-dashboard.html')
        elif path == '/ngo-dashboard':
            self.serve_template('templates/ngo-dashboard.html')
        # API endpoints
        elif path == '/api/stats':
            self.serve_api_stats()
        elif path == '/api/inventory':
            self.serve_api_inventory()
        elif path == '/api/matches':
            self.serve_api_matches()
        elif path == '/api/restaurant/stats':
            self.serve_restaurant_stats()
        elif path == '/api/restaurant/inventory':
            self.serve_restaurant_inventory()
        elif path == '/api/restaurant/matches':
            self.serve_restaurant_matches()
        elif path == '/api/ngo/stats':
            self.serve_ngo_stats()
        elif path == '/api/ngo/available-food':
            self.serve_ngo_available_food()
        elif path == '/api/ngo/matches':
            self.serve_ngo_matches()
        elif path == '/api/auth/session':
            self.serve_auth_session()
        else:
            self.send_error(404, "Not Found")
    
    def do_POST(self):
        """Handle POST requests"""
        path = urllib.parse.urlparse(self.path).path
        
        if path == '/api/auth/register':
            self.handle_auth_register()
        elif path == '/api/auth/login':
            self.handle_auth_login()
        elif path == '/api/auth/logout':
            self.handle_auth_logout()
        elif path == '/api/restaurant/submit':
            self.handle_restaurant_submit()
        elif path == '/api/ngo/request':
            self.handle_ngo_request()
        elif path == '/api/matching/run':
            self.handle_matching_run()
        else:
            self.send_error(404, "Not Found")
    
    def serve_static_file(self, path):
        """Serve static files (CSS, JS, images)"""
        file_path = path[1:]  # Remove leading /
        
        if not os.path.exists(file_path):
            self.send_error(404, "File Not Found")
            return
        
        # Determine content type
        content_type = 'text/plain'
        if path.endswith('.css'):
            content_type = 'text/css'
        elif path.endswith('.js'):
            content_type = 'application/javascript'
        elif path.endswith('.jpg') or path.endswith('.jpeg'):
            content_type = 'image/jpeg'
        elif path.endswith('.png'):
            content_type = 'image/png'
        
        try:
            with open(file_path, 'rb') as f:
                content = f.read()
            
            self.send_response(200)
            self.send_header('Content-type', content_type)
            self.send_header('Content-length', len(content))
            self.end_headers()
            self.wfile.write(content)
        except Exception as e:
            self.send_error(500, f"Error reading file: {str(e)}")
    
    def serve_template(self, template_path):
        """Serve HTML templates"""
        if not os.path.exists(template_path):
            self.send_error(404, "Template Not Found")
            return
        
        try:
            with open(template_path, 'rb') as f:
                content = f.read()
            
            self.send_response(200)
            self.send_header('Content-type', 'text/html')
            self.send_header('Content-length', len(content))
            self.end_headers()
            self.wfile.write(content)
        except Exception as e:
            self.send_error(500, f"Error reading template: {str(e)}")
    
    def serve_api_stats(self):
        """Serve API stats endpoint"""
        stats = {
            'foodQueueCount': 0,
            'ngoRequestCount': 0,
            'totalMatches': 0,
            'inventoryCount': 0
        }
        
        # Count food items
        try:
            if os.path.exists('data/food_items.txt'):
                with open('data/food_items.txt', 'r') as f:
                    stats['foodQueueCount'] = len([l for l in f if l.strip() and not l.startswith('#')])
        except Exception as e:
            print(f"Error reading food_items: {e}")
        
        # Count NGO requests
        try:
            if os.path.exists('data/ngo_requests.txt'):
                with open('data/ngo_requests.txt', 'r') as f:
                    stats['ngoRequestCount'] = len([l for l in f if l.strip() and not l.startswith('#')])
        except Exception as e:
            print(f"Error reading ngo_requests: {e}")
        
        # Count inventory items
        try:
            if os.path.exists('data/inventory.txt'):
                with open('data/inventory.txt', 'r') as f:
                    stats['inventoryCount'] = len([l for l in f if l.strip() and not l.startswith('#')])
        except Exception as e:
            print(f"Error reading inventory: {e}")
        
        # Count matches
        try:
            if os.path.exists('data/matches.txt'):
                with open('data/matches.txt', 'r') as f:
                    stats['totalMatches'] = len([l for l in f if l.strip() and not l.startswith('#')])
        except Exception as e:
            print(f"Error reading matches: {e}")
        
        # Calculate meals saved (sum of all matched quantities)
        try:
            if os.path.exists('data/matches.txt'):
                meals_saved = 0
                with open('data/matches.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 5:
                                try:
                                    meals_saved += int(parts[4])  # quantity matched
                                except:
                                    pass
                stats['mealsSaved'] = meals_saved
            else:
                stats['mealsSaved'] = 0
        except Exception as e:
            print(f"Error calculating meals saved: {e}")
            stats['mealsSaved'] = 0
        
        # Count unique restaurants
        try:
            restaurants = set()
            # Check restaurant_users.txt
            if os.path.exists('data/restaurant_users.txt'):
                with open('data/restaurant_users.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 2:
                                restaurants.add(parts[1])  # username
            # Also check legacy users.txt for backward compatibility
            if os.path.exists('data/users.txt'):
                with open('data/users.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 5:
                                try:
                                    if int(parts[4]) == 1:  # user_type == 1 (Restaurant)
                                        restaurants.add(parts[1])  # username
                                except:
                                    pass
            stats['partnerRestaurants'] = len(restaurants)
        except Exception as e:
            print(f"Error counting restaurants: {e}")
            stats['partnerRestaurants'] = 0
        
        # Count unique NGOs
        try:
            ngos = set()
            # Check ngo_users.txt
            if os.path.exists('data/ngo_users.txt'):
                with open('data/ngo_users.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 2:
                                ngos.add(parts[1])  # username
            # Also check legacy users.txt for backward compatibility
            if os.path.exists('data/users.txt'):
                with open('data/users.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 5:
                                try:
                                    if int(parts[4]) == 2:  # user_type == 2 (NGO)
                                        ngos.add(parts[1])  # username
                                except:
                                    pass
            stats['activeNGOs'] = len(ngos)
        except Exception as e:
            print(f"Error counting NGOs: {e}")
            stats['activeNGOs'] = 0
        
        # Estimate people served (assuming 1 meal = 1 person, can be adjusted)
        stats['peopleServed'] = stats.get('mealsSaved', 0)
        
        self.send_json_response(stats)
    
    def serve_api_inventory(self):
        """Serve API inventory endpoint"""
        inventory = []
        
        try:
            if os.path.exists('data/inventory.txt'):
                with open('data/inventory.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 6:
                                try:
                                    inventory.append({
                                        'food_id': int(parts[0]),
                                        'restaurant_name': parts[1],
                                        'food_type': parts[2],
                                        'available_quantity': int(parts[3]),
                                        'original_quantity': int(parts[4]),
                                        'status': parts[5]
                                    })
                                except Exception as e:
                                    print(f"Error parsing inventory line: {line}, Error: {e}")
            else:
                # Create empty file with header
                os.makedirs('data', exist_ok=True)
                with open('data/inventory.txt', 'w') as f:
                    f.write("# Food Inventory File\n")
                    f.write("# Format: food_id|restaurant_name|food_type|available_quantity|original_quantity|status\n\n")
        except Exception as e:
            print(f"Error reading inventory: {e}")
            import traceback
            traceback.print_exc()
        
        self.send_json_response(inventory)
    
    def serve_api_matches(self):
        """Serve API matches endpoint"""
        matches = []
        try:
            if os.path.exists('data/matches.txt'):
                with open('data/matches.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 7:
                                try:
                                    matches.append({
                                        'food_id': int(parts[0]),
                                        'restaurant_name': parts[1],
                                        'food_type': parts[2],
                                        'ngo_name': parts[3],
                                        'quantity': int(parts[4]),
                                        'location': parts[5],
                                        'status': parts[6],
                                        'match_time': parts[7] if len(parts) > 7 else ''
                                    })
                                except Exception as e:
                                    print(f"Error parsing match line: {line}, Error: {e}")
        except Exception as e:
            print(f"Error reading matches: {e}")
        self.send_json_response(matches)
    
    def serve_restaurant_stats(self):
        """Serve restaurant-specific stats (filtered by restaurant's name)"""
        stats = {'foodCount': 0, 'matches': 0, 'mealsDonated': 0}
        
        # Get current restaurant's name from session
        restaurant_name = None
        session = self.get_current_session()
        if session:
            restaurant_name = session.get('organization_name', '').strip() if session.get('organization_name') else None
        
        try:
            if os.path.exists('data/inventory.txt'):
                with open('data/inventory.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 6:
                                # Filter by restaurant name if logged in
                                if restaurant_name:
                                    if parts[1].strip() == restaurant_name:
                                        stats['foodCount'] += 1
                                else:
                                    stats['foodCount'] += 1
            if os.path.exists('data/matches.txt'):
                with open('data/matches.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 7:
                                # Filter by restaurant name if logged in
                                if restaurant_name:
                                    if parts[1].strip() == restaurant_name:
                                        stats['matches'] += 1
                                        try:
                                            stats['mealsDonated'] += int(parts[4])
                                        except:
                                            pass
                                else:
                                    stats['matches'] += 1
                                    try:
                                        stats['mealsDonated'] += int(parts[4])
                                    except:
                                        pass
        except Exception as e:
            print(f"Error reading restaurant stats: {e}")
        self.send_json_response(stats)
    
    def serve_restaurant_inventory(self):
        """Serve restaurant inventory (filtered by restaurant's location)"""
        inventory = []
        
        # Get current restaurant's location and name from session
        restaurant_location = None
        restaurant_name = None
        session = self.get_current_session()
        if session:
            restaurant_location = session.get('location', '').strip().lower() if session.get('location') else None
            restaurant_name = session.get('organization_name', '').strip() if session.get('organization_name') else None
        
        try:
            if os.path.exists('data/inventory.txt'):
                with open('data/inventory.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 6:
                                try:
                                    # Filter by restaurant name if logged in
                                    if restaurant_name:
                                        if parts[1].strip() == restaurant_name:
                                            inventory.append({
                                                'food_id': int(parts[0]),
                                                'restaurant_name': parts[1].strip(),
                                                'food_type': parts[2].strip(),
                                                'available_quantity': int(parts[3]),
                                                'original_quantity': int(parts[4]),
                                                'status': parts[5].strip()
                                            })
                                    else:
                                        # If not logged in, show all (shouldn't happen, but fallback)
                                        inventory.append({
                                            'food_id': int(parts[0]),
                                            'restaurant_name': parts[1].strip(),
                                            'food_type': parts[2].strip(),
                                            'available_quantity': int(parts[3]),
                                            'original_quantity': int(parts[4]),
                                            'status': parts[5].strip()
                                        })
                                except Exception as e:
                                    print(f"Error parsing inventory line: {line}, Error: {e}")
            else:
                # Create empty file with header
                os.makedirs('data', exist_ok=True)
                with open('data/inventory.txt', 'w') as f:
                    f.write("# Food Inventory File\n")
                    f.write("# Format: food_id|restaurant_name|food_type|available_quantity|original_quantity|status\n\n")
        except Exception as e:
            print(f"Error reading inventory: {e}")
            import traceback
            traceback.print_exc()
        
        self.send_json_response(inventory)
    
    def serve_restaurant_matches(self):
        """Serve restaurant matches (filtered by restaurant's name)"""
        matches = []
        
        # Get current restaurant's name from session
        restaurant_name = None
        session = self.get_current_session()
        if session:
            restaurant_name = session.get('organization_name', '').strip() if session.get('organization_name') else None
        
        try:
            if os.path.exists('data/matches.txt'):
                with open('data/matches.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 7:
                                try:
                                    # Filter by restaurant name if logged in
                                    if restaurant_name:
                                        if parts[1].strip() == restaurant_name:
                                            matches.append({
                                                'food_type': parts[2].strip(),
                                                'ngo_name': parts[3].strip(),
                                                'quantity': int(parts[4]),
                                                'status': parts[6].strip()
                                            })
                                    else:
                                        # If not logged in, show all (shouldn't happen, but fallback)
                                        matches.append({
                                            'food_type': parts[2].strip(),
                                            'ngo_name': parts[3].strip(),
                                            'quantity': int(parts[4]),
                                            'status': parts[6].strip()
                                        })
                                except Exception as e:
                                    print(f"Error parsing match line: {line}, Error: {e}")
                                    pass
        except Exception as e:
            print(f"Error reading restaurant matches: {e}")
        self.send_json_response(matches)
    
    def serve_ngo_stats(self):
        """Serve NGO-specific stats (filtered by NGO's name)"""
        stats = {'activeRequests': 0, 'totalMatches': 0, 'mealsReceived': 0}
        
        # Get current NGO's name from session
        ngo_name = None
        session = self.get_current_session()
        if session:
            ngo_name = session.get('organization_name', '').strip() if session.get('organization_name') else None
        
        try:
            if os.path.exists('data/ngo_requests.txt'):
                with open('data/ngo_requests.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 6:
                                # Filter by NGO name if logged in
                                if ngo_name:
                                    if parts[0].strip() == ngo_name:
                                        stats['activeRequests'] += 1
                                else:
                                    stats['activeRequests'] += 1
            if os.path.exists('data/matches.txt'):
                with open('data/matches.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 7:
                                # Filter by NGO name if logged in
                                if ngo_name:
                                    if parts[3].strip() == ngo_name:
                                        stats['totalMatches'] += 1
                                        try:
                                            stats['mealsReceived'] += int(parts[4])
                                        except:
                                            pass
                                else:
                                    stats['totalMatches'] += 1
                                    try:
                                        stats['mealsReceived'] += int(parts[4])
                                    except:
                                        pass
        except Exception as e:
            print(f"Error reading NGO stats: {e}")
        self.send_json_response(stats)
    
    def serve_ngo_available_food(self):
        """Serve available food for NGOs (filtered by NGO's location)"""
        food_items = []
        
        # Get current NGO's location from session
        ngo_location = None
        session = self.get_current_session()
        if session:
            ngo_location = session.get('location', '').strip().lower() if session.get('location') else None
        
        try:
            if os.path.exists('data/food_items.txt'):
                with open('data/food_items.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 6:
                                try:
                                    expiry_time = int(parts[3])
                                    quantity = int(parts[2])
                                    food_location = parts[4].strip().lower() if len(parts) > 4 else ''
                                    
                                    # Only show non-expired items with quantity > 0
                                    if expiry_time > int(time.time()) and quantity > 0:
                                        # Filter by location if NGO is logged in
                                        if ngo_location:
                                            if food_location == ngo_location:
                                                food_items.append({
                                                    'restaurant_name': parts[0].strip(),
                                                    'food_type': parts[1].strip(),
                                                    'quantity': quantity,
                                                    'expiry_time': expiry_time,
                                                    'location': parts[4].strip(),
                                                    'id': int(parts[5])
                                                })
                                        else:
                                            # If not logged in, show all (for public view)
                                            food_items.append({
                                                'restaurant_name': parts[0].strip(),
                                                'food_type': parts[1].strip(),
                                                'quantity': quantity,
                                                'expiry_time': expiry_time,
                                                'location': parts[4].strip(),
                                                'id': int(parts[5])
                                            })
                                except Exception as e:
                                    print(f"Error parsing food item: {line}, Error: {e}")
                                    pass
        except Exception as e:
            print(f"Error reading available food: {e}")
        self.send_json_response(food_items)
    
    def serve_ngo_matches(self):
        """Serve NGO matches (filtered by NGO's name)"""
        matches = []
        
        # Get current NGO's name from session
        ngo_name = None
        session = self.get_current_session()
        if session:
            ngo_name = session.get('organization_name', '').strip() if session.get('organization_name') else None
        
        try:
            if os.path.exists('data/matches.txt'):
                with open('data/matches.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 7:
                                try:
                                    # Filter by NGO name if logged in
                                    if ngo_name:
                                        if parts[3].strip() == ngo_name:
                                            matches.append({
                                                'food_type': parts[2].strip(),
                                                'restaurant_name': parts[1].strip(),
                                                'quantity': int(parts[4]),
                                                'location': parts[5].strip(),
                                                'status': parts[6].strip()
                                            })
                                    else:
                                        # If not logged in, show all (shouldn't happen, but fallback)
                                        matches.append({
                                            'food_type': parts[2].strip(),
                                            'restaurant_name': parts[1].strip(),
                                            'quantity': int(parts[4]),
                                            'location': parts[5].strip(),
                                            'status': parts[6].strip()
                                        })
                                except Exception as e:
                                    print(f"Error parsing match line: {line}, Error: {e}")
                                    pass
        except Exception as e:
            print(f"Error reading NGO matches: {e}")
        self.send_json_response(matches)
    
    def handle_auth_register(self):
        """Handle user registration"""
        content_length = int(self.headers.get('Content-Length', 0))
        post_data = self.rfile.read(content_length)
        
        try:
            data = json.loads(post_data.decode('utf-8'))
            username = data.get('username', '').strip()
            password = data.get('password', '').strip()
            email = data.get('email', '').strip()
            user_type = int(data.get('userType', 0))  # 1=Restaurant, 2=NGO
            organization_name = data.get('organizationName', '').strip()
            location = data.get('location', '').strip()
            
            # Validate input
            if not username or not password or not email or not organization_name or not location:
                self.send_json_response({'success': False, 'error': 'All fields are required'}, status=400)
                return
            
            if user_type not in [1, 2]:
                self.send_json_response({'success': False, 'error': 'Invalid user type'}, status=400)
                return
            
            # Determine which file to use based on user type
            if user_type == 1:
                user_file = 'data/restaurant_users.txt'
            elif user_type == 2:
                user_file = 'data/ngo_users.txt'
            else:
                user_file = 'data/users.txt'  # Fallback for admin
            
            os.makedirs('data', exist_ok=True)
            
            # Check if user already exists in any user file
            for check_file in ['data/restaurant_users.txt', 'data/ngo_users.txt', 'data/users.txt']:
                if os.path.exists(check_file):
                    with open(check_file, 'r') as f:
                        for line in f:
                            if line.strip() and not line.startswith('#'):
                                parts = line.split('|')
                                if len(parts) >= 2 and parts[1] == username:
                                    self.send_json_response({'success': False, 'error': 'Username already exists'}, status=400)
                                    return
            
            # Get next user ID (check all user files to find max ID)
            next_user_id = 1001
            for check_file in ['data/restaurant_users.txt', 'data/ngo_users.txt', 'data/users.txt']:
                if os.path.exists(check_file):
                    with open(check_file, 'r') as f:
                        for line in f:
                            if line.strip() and not line.startswith('#'):
                                parts = line.split('|')
                                if len(parts) > 0:
                                    try:
                                        user_id = int(parts[0])
                                        if user_id >= next_user_id:
                                            next_user_id = user_id + 1
                                    except:
                                        pass
            
            # Hash password
            password_hash = hash_password(password)
            
            # Save to appropriate file
            file_exists = os.path.exists(user_file)
            with open(user_file, 'a') as f:
                if not file_exists:
                    if user_type == 1:
                        f.write("# Restaurant Users Database File\n")
                    elif user_type == 2:
                        f.write("# NGO Users Database File\n")
                    else:
                        f.write("# User Database File\n")
                    f.write("# Format: user_id|username|password_hash|email|user_type|organization_name|location|created_at|is_active\n")
                    f.write("# User types: 1=Restaurant, 2=NGO, 3=Admin\n\n")
                
                created_at = int(time.time())
                f.write(f"{next_user_id}|{username}|{password_hash}|{email}|{user_type}|{organization_name}|{location}|{created_at}|1\n")
            
            self.send_json_response({
                'success': True,
                'message': 'User registered successfully',
                'user_id': next_user_id
            })
        except Exception as e:
            import traceback
            traceback.print_exc()
            self.send_json_response({'success': False, 'error': str(e)}, status=400)
    
    def handle_auth_login(self):
        """Handle user login"""
        content_length = int(self.headers.get('Content-Length', 0))
        post_data = self.rfile.read(content_length)
        
        try:
            data = json.loads(post_data.decode('utf-8'))
            username = data.get('username', '').strip()
            password = data.get('password', '').strip()
            expected_user_type = data.get('userType', None)  # 1=Restaurant, 2=NGO
            
            if not username or not password:
                self.send_json_response({'success': False, 'error': 'Username and password are required'}, status=400)
                return
            
            # Find user in appropriate file based on expected user type
            user_files = []
            if expected_user_type == 1:
                user_files = ['data/restaurant_users.txt']
            elif expected_user_type == 2:
                user_files = ['data/ngo_users.txt']
            else:
                # Check all files if user type not specified
                user_files = ['data/restaurant_users.txt', 'data/ngo_users.txt', 'data/users.txt']
            
            user_found = None
            for user_file in user_files:
                if os.path.exists(user_file):
                    with open(user_file, 'r') as f:
                        for line in f:
                            if line.strip() and not line.startswith('#'):
                                parts = line.split('|')
                                if len(parts) >= 9 and parts[1] == username:
                                    # Check password
                                    stored_hash = parts[2].strip()
                                    password_hash = hash_password(password)
                                    
                                    # Try both 32-bit and 64-bit hashes for compatibility
                                    # (in case users were created on different platforms)
                                    hash_val_32 = 5381
                                    for c in password:
                                        hash_val_32 = ((hash_val_32 << 5) + hash_val_32 + ord(c)) & 0xFFFFFFFF
                                    second_hash_32 = (hash_val_32 * 31) & 0xFFFFFFFF
                                    password_hash_32 = f"{hash_val_32:016x}{second_hash_32:016x}"
                                    
                                    if stored_hash == password_hash or stored_hash == password_hash_32:
                                        user_found = {
                                            'user_id': int(parts[0]),
                                            'username': parts[1],
                                            'email': parts[3],
                                            'user_type': int(parts[4]),
                                            'organization_name': parts[5],
                                            'location': parts[6],
                                            'is_active': int(parts[8])
                                        }
                                        break
                    if user_found:
                        break
            
            if not user_found:
                self.send_json_response({'success': False, 'error': 'Invalid username or password'}, status=401)
                return
            
            if user_found['is_active'] == 0:
                self.send_json_response({'success': False, 'error': 'Account is deactivated'}, status=403)
                return
            
            # Check if user type matches the dashboard they're trying to access
            if expected_user_type is not None:
                if user_found['user_type'] != expected_user_type:
                    if expected_user_type == 1:
                        self.send_json_response({'success': False, 'error': 'This account is not a restaurant. Please login to NGO dashboard.'}, status=403)
                    elif expected_user_type == 2:
                        self.send_json_response({'success': False, 'error': 'This account is not an NGO. Please login to Restaurant dashboard.'}, status=403)
                    else:
                        self.send_json_response({'success': False, 'error': 'Invalid user type for this dashboard.'}, status=403)
                    return
            
            # Create session
            session_id = create_session(
                user_found['username'],
                user_found['user_type'],
                user_found['organization_name'],
                user_found['location']
            )
            
            # Set cookie
            response_data = {
                'success': True,
                'message': 'Login successful',
                'user': {
                    'username': user_found['username'],
                    'user_type': user_found['user_type'],
                    'organization_name': user_found['organization_name'],
                    'location': user_found['location']
                }
            }
            
            response = json.dumps(response_data).encode('utf-8')
            self.send_response(200)
            self.send_header('Content-type', 'application/json')
            self.send_header('Set-Cookie', f'session_id={session_id}; Path=/; HttpOnly')
            self.send_header('Access-Control-Allow-Origin', '*')
            self.send_header('Content-length', len(response))
            self.end_headers()
            self.wfile.write(response)
        except Exception as e:
            import traceback
            traceback.print_exc()
            self.send_json_response({'success': False, 'error': str(e)}, status=400)
    
    def handle_auth_logout(self):
        """Handle user logout"""
        session_id = self.get_session_from_cookie()
        if session_id:
            delete_session(session_id)
        
        self.send_json_response({'success': True, 'message': 'Logged out successfully'})
    
    def serve_auth_session(self):
        """Get current session information"""
        session = self.get_current_session()
        if session:
            self.send_json_response({
                'success': True,
                'authenticated': True,
                'user': {
                    'username': session['username'],
                    'user_type': session['user_type'],
                    'organization_name': session['organization_name'],
                    'location': session['location']
                }
            })
        else:
            self.send_json_response({
                'success': True,
                'authenticated': False
            })
    
    def handle_restaurant_submit(self):
        """Handle restaurant food submission"""
        # Check authentication
        if not self.require_auth(user_type=1):
            self.send_json_response({'success': False, 'error': 'Authentication required. Please login as a restaurant.'}, status=401)
            return
        
        session = self.get_current_session()
        content_length = int(self.headers['Content-Length'])
        post_data = self.rfile.read(content_length)
        
        try:
            data = json.loads(post_data.decode('utf-8'))
            # Use authenticated user's organization name and location
            data['restaurantName'] = session['organization_name']
            data['location'] = session['location'].strip() if session.get('location') else ''
            
            # Save to food_items.txt
            import time
            from datetime import datetime
            
            # Create data directory if it doesn't exist
            os.makedirs('data', exist_ok=True)
            
            # Calculate expiry time
            expiry_time = int(time.time()) + int(data.get('expiryHours', 2) * 3600)
            
            # Generate food ID (get next ID from file)
            food_id = self.get_next_food_id()
            
            # Append to food_items.txt
            with open('data/food_items.txt', 'a') as f:
                f.write(f"{data['restaurantName']}|{data['foodType']}|{data['quantity']}|{expiry_time}|{data['location']}|{food_id}\n")
            
            # Also save to inventory.txt
            with open('data/inventory.txt', 'a') as f:
                f.write(f"{food_id}|{data['restaurantName']}|{data['foodType']}|{data['quantity']}|{data['quantity']}|available\n")
            
            self.send_json_response({'success': True, 'message': 'Food item submitted', 'food_id': food_id})
        except Exception as e:
            import traceback
            traceback.print_exc()
            self.send_json_response({'success': False, 'error': str(e)}, status=400)
    
    def handle_ngo_request(self):
        """Handle NGO food request"""
        # Check authentication
        if not self.require_auth(user_type=2):
            self.send_json_response({'success': False, 'error': 'Authentication required. Please login as an NGO.'}, status=401)
            return
        
        session = self.get_current_session()
        content_length = int(self.headers['Content-Length'])
        post_data = self.rfile.read(content_length)
        
        try:
            data = json.loads(post_data.decode('utf-8'))
            # Use authenticated user's organization name
            data['ngoName'] = session['organization_name']
            data['location'] = session['location'].strip() if session.get('location') else ''
            
            # Create data directory if it doesn't exist
            os.makedirs('data', exist_ok=True)
            
            # Generate request ID
            request_id = self.get_next_request_id()
            
            # Append to ngo_requests.txt
            with open('data/ngo_requests.txt', 'a') as f:
                f.write(f"{data['ngoName']}|{data['foodType']}|{data['quantityNeeded']}|{data['location']}|{data['priority']}|{request_id}\n")
            
            self.send_json_response({'success': True, 'message': 'Request submitted', 'request_id': request_id})
        except Exception as e:
            import traceback
            traceback.print_exc()
            self.send_json_response({'success': False, 'error': str(e)}, status=400)
    
    def handle_matching_run(self):
        """Handle matching algorithm run"""
        import time
        
        try:
            # Read food items
            food_items = []
            if os.path.exists('data/food_items.txt'):
                with open('data/food_items.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 6:
                                try:
                                    expiry_time = int(parts[3])
                                    quantity = int(parts[2])
                                    # Only process non-expired items with quantity > 0
                                    if expiry_time > int(time.time()) and quantity > 0:
                                        food_items.append({
                                            'restaurant_name': parts[0].strip(),
                                            'food_type': parts[1].strip(),
                                            'quantity': quantity,
                                            'expiry_time': expiry_time,
                                            'location': parts[4].strip() if len(parts) > 4 else '',
                                            'id': int(parts[5])
                                        })
                                except Exception as e:
                                    print(f"Error parsing food item: {line}, Error: {e}")
                                    pass
            
            # Sort by expiry time (earliest first)
            food_items.sort(key=lambda x: x['expiry_time'])
            
            # Read NGO requests
            ngo_requests = []
            if os.path.exists('data/ngo_requests.txt'):
                with open('data/ngo_requests.txt', 'r') as f:
                    for line in f:
                        line = line.strip()
                        if line and not line.startswith('#'):
                            parts = line.split('|')
                            if len(parts) >= 6:
                                try:
                                    ngo_requests.append({
                                        'ngo_name': parts[0].strip(),
                                        'food_type': parts[1].strip(),
                                        'quantity_needed': int(parts[2]),
                                        'location': parts[3].strip() if len(parts) > 3 else '',
                                        'priority': int(parts[4]),
                                        'request_id': int(parts[5])
                                    })
                                except:
                                    pass
            
            # Create matches file if it doesn't exist
            os.makedirs('data', exist_ok=True)
            if not os.path.exists('data/matches.txt'):
                with open('data/matches.txt', 'w') as f:
                    f.write("# Matches File\n")
                    f.write("# Format: food_id|restaurant_name|food_type|ngo_name|quantity|location|status|match_time\n\n")
            
            matches_count = 0
            matched_food_ids = set()
            matched_request_ids = set()
            
            # Match food items with NGO requests
            for food in food_items:
                if food['id'] in matched_food_ids:
                    continue
                    
                for request in ngo_requests:
                    if request['request_id'] in matched_request_ids:
                        continue
                    
                    # Check location match (case-insensitive, trimmed)
                    food_location = food['location'].strip().lower() if food.get('location') else ''
                    request_location = request['location'].strip().lower() if request.get('location') else ''
                    
                    if food_location == request_location and food_location:
                        # Check if food type matches (or "Any Food")
                        if request['food_type'].lower() == 'any food' or food['food_type'].lower() == request['food_type'].lower():
                            # Check quantity
                            if food['quantity'] >= request['quantity_needed']:
                                # Full match
                                quantity_matched = request['quantity_needed']
                                remaining = food['quantity'] - request['quantity_needed']
                                
                                # Save match
                                with open('data/matches.txt', 'a') as f:
                                    match_time = int(time.time())
                                    f.write(f"{food['id']}|{food['restaurant_name']}|{food['food_type']}|{request['ngo_name']}|{quantity_matched}|{food['location']}|matched|{match_time}\n")
                                
                                # Update inventory
                                self.update_inventory_quantity(food['id'], quantity_matched)
                                
                                # Update food items (remove or update quantity)
                                if remaining > 0:
                                    self.update_food_item_quantity(food['id'], remaining)
                                else:
                                    self.remove_food_item(food['id'])
                                
                                # Remove request
                                self.remove_ngo_request(request['request_id'])
                                
                                matched_food_ids.add(food['id'])
                                matched_request_ids.add(request['request_id'])
                                matches_count += 1
                                break
                            elif food['quantity'] > 0:
                                # Partial match
                                quantity_matched = food['quantity']
                                
                                # Save match
                                with open('data/matches.txt', 'a') as f:
                                    match_time = int(time.time())
                                    f.write(f"{food['id']}|{food['restaurant_name']}|{food['food_type']}|{request['ngo_name']}|{quantity_matched}|{food['location']}|partial|{match_time}\n")
                                
                                # Update inventory
                                self.update_inventory_quantity(food['id'], quantity_matched)
                                
                                # Update request quantity
                                self.update_ngo_request_quantity(request['request_id'], request['quantity_needed'] - quantity_matched)
                                
                                # Remove food item (fully allocated)
                                self.remove_food_item(food['id'])
                                
                                matched_food_ids.add(food['id'])
                                matches_count += 1
                                break
            
            self.send_json_response({
                'success': True, 
                'message': f'Matching completed. {matches_count} matches found.',
                'matches_count': matches_count
            })
        except Exception as e:
            import traceback
            traceback.print_exc()
            self.send_json_response({'success': False, 'error': str(e)}, status=500)
    
    def update_inventory_quantity(self, food_id, allocated_quantity):
        """Update inventory quantity after allocation"""
        try:
            lines = []
            if os.path.exists('data/inventory.txt'):
                with open('data/inventory.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.strip().split('|')
                            if len(parts) >= 6 and int(parts[0]) == food_id:
                                new_quantity = int(parts[3]) - allocated_quantity
                                if new_quantity <= 0:
                                    parts[5] = 'allocated'
                                    parts[3] = '0'
                                else:
                                    parts[3] = str(new_quantity)
                                line = '|'.join(parts) + '\n'
                            lines.append(line)
                        else:
                            lines.append(line)
                
                with open('data/inventory.txt', 'w') as f:
                    f.writelines(lines)
        except Exception as e:
            print(f"Error updating inventory: {e}")
    
    def update_food_item_quantity(self, food_id, new_quantity):
        """Update food item quantity in food_items.txt"""
        try:
            lines = []
            if os.path.exists('data/food_items.txt'):
                with open('data/food_items.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.strip().split('|')
                            if len(parts) >= 6 and int(parts[5]) == food_id:
                                parts[2] = str(new_quantity)
                                line = '|'.join(parts) + '\n'
                            lines.append(line)
                        else:
                            lines.append(line)
                
                with open('data/food_items.txt', 'w') as f:
                    f.writelines(lines)
        except Exception as e:
            print(f"Error updating food item: {e}")
    
    def remove_food_item(self, food_id):
        """Remove food item from food_items.txt"""
        try:
            lines = []
            if os.path.exists('data/food_items.txt'):
                with open('data/food_items.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.strip().split('|')
                            if len(parts) >= 6 and int(parts[5]) == food_id:
                                continue  # Skip this line
                            lines.append(line)
                        else:
                            lines.append(line)
                
                with open('data/food_items.txt', 'w') as f:
                    f.writelines(lines)
        except Exception as e:
            print(f"Error removing food item: {e}")
    
    def update_ngo_request_quantity(self, request_id, new_quantity):
        """Update NGO request quantity"""
        try:
            lines = []
            if os.path.exists('data/ngo_requests.txt'):
                with open('data/ngo_requests.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.strip().split('|')
                            if len(parts) >= 6 and int(parts[5]) == request_id:
                                parts[2] = str(new_quantity)
                                line = '|'.join(parts) + '\n'
                            lines.append(line)
                        else:
                            lines.append(line)
                
                with open('data/ngo_requests.txt', 'w') as f:
                    f.writelines(lines)
        except Exception as e:
            print(f"Error updating NGO request: {e}")
    
    def remove_ngo_request(self, request_id):
        """Remove NGO request from ngo_requests.txt"""
        try:
            lines = []
            if os.path.exists('data/ngo_requests.txt'):
                with open('data/ngo_requests.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.strip().split('|')
                            if len(parts) >= 6 and int(parts[5]) == request_id:
                                continue  # Skip this line
                            lines.append(line)
                        else:
                            lines.append(line)
                
                with open('data/ngo_requests.txt', 'w') as f:
                    f.writelines(lines)
        except Exception as e:
            print(f"Error removing NGO request: {e}")
    
    def get_next_food_id(self):
        """Get next food ID from inventory file"""
        try:
            if os.path.exists('data/inventory.txt'):
                max_id = 0
                with open('data/inventory.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.strip().split('|')
                            if len(parts) > 0:
                                try:
                                    food_id = int(parts[0])
                                    if food_id > max_id:
                                        max_id = food_id
                                except:
                                    pass
                return max_id + 1
        except:
            pass
        return 1
    
    def get_next_request_id(self):
        """Get next request ID from requests file"""
        try:
            if os.path.exists('data/ngo_requests.txt'):
                max_id = 0
                with open('data/ngo_requests.txt', 'r') as f:
                    for line in f:
                        if line.strip() and not line.startswith('#'):
                            parts = line.strip().split('|')
                            if len(parts) >= 6:
                                try:
                                    req_id = int(parts[5])
                                    if req_id > max_id:
                                        max_id = req_id
                                except:
                                    pass
                return max_id + 1
        except:
            pass
        return 1001
    
    def send_json_response(self, data, status=200):
        """Send JSON response"""
        json_data = json.dumps(data).encode('utf-8')
        self.send_response(status)
        self.send_header('Content-type', 'application/json')
        self.send_header('Access-Control-Allow-Origin', '*')
        self.send_header('Content-length', len(json_data))
        self.end_headers()
        self.wfile.write(json_data)
    
    def get_session_from_cookie(self):
        """Get session ID from cookie header"""
        cookie_header = self.headers.get('Cookie', '')
        if not cookie_header:
            return None
        
        for cookie in cookie_header.split(';'):
            cookie = cookie.strip()
            if cookie.startswith('session_id='):
                return cookie.split('=', 1)[1]
        return None
    
    def get_current_session(self):
        """Get current session data"""
        session_id = self.get_session_from_cookie()
        if not session_id:
            return None
        return get_session(session_id)
    
    def require_auth(self, user_type=None):
        """Check if user is authenticated, optionally check user type"""
        session = self.get_current_session()
        if not session:
            return False
        if user_type is not None and session.get('user_type') != user_type:
            return False
        return True
    
    def log_message(self, format, *args):
        """Override to customize logging"""
        print(f"[{self.address_string()}] {format % args}")

def migrate_users_on_startup():
    """Migrate existing users.txt to separate files (one-time migration)"""
    if not os.path.exists('data/users.txt'):
        return
    
    try:
        restaurants = []
        ngos = []
        admins = []
        
        with open('data/users.txt', 'r') as f:
            for line in f:
                if line.strip() and not line.startswith('#'):
                    parts = line.split('|')
                    if len(parts) >= 5:
                        try:
                            user_type = int(parts[4])
                            if user_type == 1:
                                restaurants.append(line)
                            elif user_type == 2:
                                ngos.append(line)
                            else:
                                admins.append(line)
                        except:
                            pass
        
        os.makedirs('data', exist_ok=True)
        
        # Write to separate files
        if restaurants:
            with open('data/restaurant_users.txt', 'w') as f:
                f.write("# Restaurant Users Database File\n")
                f.write("# Format: user_id|username|password_hash|email|user_type|organization_name|location|created_at|is_active\n")
                f.write("# User types: 1=Restaurant, 2=NGO, 3=Admin\n\n")
                for line in restaurants:
                    f.write(line)
            print(f"Migrated {len(restaurants)} restaurant users to data/restaurant_users.txt")
        
        if ngos:
            with open('data/ngo_users.txt', 'w') as f:
                f.write("# NGO Users Database File\n")
                f.write("# Format: user_id|username|password_hash|email|user_type|organization_name|location|created_at|is_active\n")
                f.write("# User types: 1=Restaurant, 2=NGO, 3=Admin\n\n")
                for line in ngos:
                    f.write(line)
            print(f"Migrated {len(ngos)} NGO users to data/ngo_users.txt")
        
        if admins:
            with open('data/users.txt', 'w') as f:
                f.write("# User Database File (Admin users)\n")
                f.write("# Format: user_id|username|password_hash|email|user_type|organization_name|location|created_at|is_active\n")
                f.write("# User types: 1=Restaurant, 2=NGO, 3=Admin\n\n")
                for line in admins:
                    f.write(line)
        else:
            # If no admins, backup old file
            import shutil
            if os.path.exists('data/users_backup.txt'):
                os.remove('data/users_backup.txt')
            shutil.move('data/users.txt', 'data/users_backup.txt')
            print("Migrated all users. Old users.txt backed up to users_backup.txt")
    except Exception as e:
        print(f"Error migrating users: {e}")

def run_server():
    """Run the web server"""
    # Migrate existing users on startup (one-time)
    migrate_users_on_startup()
    
    server_address = ('', PORT)
    httpd = HTTPServer(server_address, FoodBridgeHandler)
    print(f"FoodBridge Web Server running on http://localhost:{PORT}")
    print("Press Ctrl+C to stop the server")
    try:
        httpd.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down server...")
        httpd.shutdown()

if __name__ == '__main__':
    run_server()

