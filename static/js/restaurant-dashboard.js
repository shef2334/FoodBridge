// FoodBridge Restaurant Dashboard JavaScript

const API_BASE = 'http://localhost:8080/api';
let currentUser = null;
let isLoginMode = true;

// Check authentication status on page load
async function checkAuth() {
    try {
        const response = await fetch(`${API_BASE}/auth/session`, {
            credentials: 'include'
        });
        
        if (!response.ok || response.status === 404) {
            // If endpoint doesn't exist or error, show login modal
            showAuthModal();
            return;
        }
        
        let result;
        try {
            result = await response.json();
        } catch (jsonError) {
            // If response is not JSON (e.g., HTML error page), show login modal
            showAuthModal();
            return;
        }
        
        if (result && result.authenticated) {
            currentUser = result.user;
            document.getElementById('userName').textContent = result.user.organization_name;
            document.getElementById('loginBtn').style.display = 'none';
            document.getElementById('logoutBtn').style.display = 'inline-block';
            document.getElementById('restaurantName').value = result.user.organization_name;
            document.getElementById('restaurantLocation').value = result.user.location;
        } else {
            document.getElementById('loginBtn').style.display = 'inline-block';
            document.getElementById('logoutBtn').style.display = 'none';
            // Show login modal automatically if not authenticated
            showAuthModal();
        }
    } catch (error) {
        console.error('Error checking auth:', error);
        // Show login modal on error
        showAuthModal();
    }
}

// Show auth modal
function showAuthModal() {
    document.getElementById('authModal').style.display = 'block';
    isLoginMode = true;
    updateAuthModal();
}

// Close auth modal
function closeAuthModal() {
    document.getElementById('authModal').style.display = 'none';
    document.getElementById('authForm').reset();
}

// Toggle between login and register
function toggleAuthMode() {
    isLoginMode = !isLoginMode;
    updateAuthModal();
}

// Update auth modal
function updateAuthModal() {
    const title = document.getElementById('authTitle');
    const submitBtn = document.getElementById('authSubmitBtn');
    const registerFields = document.getElementById('registerFields');
    const toggleBtn = document.querySelector('button[onclick="toggleAuthMode()"]');
    
    if (isLoginMode) {
        title.textContent = 'Login';
        submitBtn.textContent = 'Login';
        toggleBtn.textContent = 'Switch to Register';
        registerFields.style.display = 'none';
    } else {
        title.textContent = 'Register Restaurant';
        submitBtn.textContent = 'Register';
        toggleBtn.textContent = 'Switch to Login';
        registerFields.style.display = 'block';
    }
}

// Show error message
function showError(message) {
    const errorDiv = document.getElementById('authError');
    if (errorDiv) {
        errorDiv.textContent = message;
        errorDiv.style.display = 'block';
        errorDiv.style.color = '#dc3545';
        errorDiv.style.padding = '10px';
        errorDiv.style.marginBottom = '15px';
        errorDiv.style.backgroundColor = '#f8d7da';
        errorDiv.style.border = '1px solid #f5c6cb';
        errorDiv.style.borderRadius = '4px';
        setTimeout(() => {
            errorDiv.style.display = 'none';
        }, 5000);
    } else {
        alert(message);
    }
}

// Show success message
function showSuccess(message) {
    const errorDiv = document.getElementById('authError');
    if (errorDiv) {
        errorDiv.textContent = message;
        errorDiv.style.display = 'block';
        errorDiv.style.color = '#155724';
        errorDiv.style.padding = '10px';
        errorDiv.style.marginBottom = '15px';
        errorDiv.style.backgroundColor = '#d4edda';
        errorDiv.style.border = '1px solid #c3e6cb';
        errorDiv.style.borderRadius = '4px';
        setTimeout(() => {
            errorDiv.style.display = 'none';
        }, 3000);
    }
}

// Handle authentication
async function handleAuth(event) {
    event.preventDefault();
    
    const username = document.getElementById('authUsername').value.trim();
    const password = document.getElementById('authPassword').value;
    
    // Basic validation
    if (!username || !password) {
        showError('Please fill in all required fields');
        return;
    }
    
    if (password.length < 3) {
        showError('Password must be at least 3 characters long');
        return;
    }
    
    const submitBtn = document.getElementById('authSubmitBtn');
    const originalText = submitBtn.textContent;
    submitBtn.disabled = true;
    submitBtn.textContent = 'Processing...';
    
    if (isLoginMode) {
        // Login
        try {
            const response = await fetch(`${API_BASE}/auth/login`, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                },
                credentials: 'include',
                body: JSON.stringify({ username, password, userType: 1 }) // 1 = Restaurant
            });
            
            if (!response.ok) {
                let errorMsg = 'Login failed';
                try {
                    const errorData = await response.json();
                    errorMsg = errorData.error || errorMsg;
                } catch (e) {
                    if (response.status === 404) {
                        errorMsg = 'Server endpoint not found. Please restart the server.';
                    } else {
                        errorMsg = `Server error (${response.status}). Please try again.`;
                    }
                }
                showError(errorMsg);
                submitBtn.disabled = false;
                submitBtn.textContent = originalText;
                return;
            }
            
            let result;
            try {
                result = await response.json();
            } catch (jsonError) {
                showError('Invalid response from server. Please restart the server.');
                submitBtn.disabled = false;
                submitBtn.textContent = originalText;
                return;
            }
            
            if (result && result.success) {
                currentUser = result.user;
                document.getElementById('userName').textContent = result.user.organization_name;
                document.getElementById('loginBtn').style.display = 'none';
                document.getElementById('logoutBtn').style.display = 'inline-block';
                document.getElementById('restaurantName').value = result.user.organization_name;
                document.getElementById('restaurantLocation').value = result.user.location;
                showSuccess('Login successful!');
                setTimeout(() => {
                    closeAuthModal();
                    refreshDashboard();
                }, 500);
            } else {
                showError(result.error || 'Invalid credentials');
                submitBtn.disabled = false;
                submitBtn.textContent = originalText;
            }
        } catch (error) {
            console.error('Error:', error);
            showError('Network error. Please check if the server is running.');
            submitBtn.disabled = false;
            submitBtn.textContent = originalText;
        }
    } else {
        // Register
        const email = document.getElementById('authEmail').value.trim();
        const orgName = document.getElementById('authOrgName').value.trim();
        const location = document.getElementById('authLocation').value;
        
        if (!email || !orgName || !location || location === 'Select location') {
            showError('All fields are required');
            submitBtn.disabled = false;
            submitBtn.textContent = originalText;
            return;
        }
        
        if (!email.includes('@')) {
            showError('Please enter a valid email address');
            submitBtn.disabled = false;
            submitBtn.textContent = originalText;
            return;
        }
        
        try {
            const response = await fetch(`${API_BASE}/auth/register`, {
                method: 'POST',
                headers: {
                    'Content-Type': 'application/json',
                },
                body: JSON.stringify({
                    username,
                    password,
                    email,
                    userType: 1, // Restaurant
                    organizationName: orgName,
                    location
                })
            });
            
            if (!response.ok) {
                let errorMsg = 'Registration failed';
                try {
                    const errorData = await response.json();
                    errorMsg = errorData.error || errorMsg;
                } catch (e) {
                    if (response.status === 404) {
                        errorMsg = 'Server endpoint not found. Please restart the server.';
                    } else {
                        errorMsg = `Server error (${response.status}). Please try again.`;
                    }
                }
                showError(errorMsg);
                submitBtn.disabled = false;
                submitBtn.textContent = originalText;
                return;
            }
            
            let result;
            try {
                result = await response.json();
            } catch (jsonError) {
                showError('Invalid response from server. Please restart the server.');
                submitBtn.disabled = false;
                submitBtn.textContent = originalText;
                return;
            }
            
            if (result && result.success) {
                showSuccess('Registration successful! Please login.');
                setTimeout(() => {
                    isLoginMode = true;
                    updateAuthModal();
                    document.getElementById('authForm').reset();
                }, 1500);
            } else {
                showError(result.error || 'Registration failed. Please try again.');
            }
            submitBtn.disabled = false;
            submitBtn.textContent = originalText;
        } catch (error) {
            console.error('Error:', error);
            showError('Network error. Please check if the server is running.');
            submitBtn.disabled = false;
            submitBtn.textContent = originalText;
        }
    }
}

// Handle logout
async function handleLogout() {
    try {
        await fetch(`${API_BASE}/auth/logout`, {
            method: 'POST',
            credentials: 'include'
        });
        
        currentUser = null;
        document.getElementById('userName').textContent = 'Restaurant Dashboard';
        document.getElementById('loginBtn').style.display = 'inline-block';
        document.getElementById('logoutBtn').style.display = 'none';
        document.getElementById('restaurantName').value = '';
        document.getElementById('restaurantLocation').value = '';
    } catch (error) {
        console.error('Error:', error);
    }
}

// Submit restaurant food
async function submitRestaurant(event) {
    event.preventDefault();
    
    const formData = {
        restaurantName: document.getElementById('restaurantName').value,
        foodType: document.getElementById('foodType').value,
        quantity: parseInt(document.getElementById('foodQuantity').value),
        location: document.getElementById('restaurantLocation').value,
        expiryHours: parseFloat(document.getElementById('expiryHours').value)
    };
    
    try {
        const response = await fetch(`${API_BASE}/restaurant/submit`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify(formData)
        });
        
        const result = await response.json();
        
        if (response.ok && result.success) {
            alert('Food item submitted successfully!');
            document.getElementById('restaurantForm').reset();
            setTimeout(refreshDashboard, 500);
        } else {
            alert('Error submitting food item: ' + (result.error || 'Unknown error'));
        }
    } catch (error) {
        console.error('Error:', error);
        alert('Failed to submit food item. Please try again.');
    }
}

// Refresh dashboard data
async function refreshDashboard() {
    try {
        // Fetch restaurant stats
        const statsResponse = await fetch(`${API_BASE}/restaurant/stats`);
        if (statsResponse.ok) {
            const stats = await statsResponse.json();
            document.getElementById('restaurantFoodCount').textContent = stats.foodCount || 0;
            document.getElementById('restaurantMatches').textContent = stats.matches || 0;
            document.getElementById('restaurantMeals').textContent = stats.mealsDonated || 0;
        }
        
        // Fetch restaurant inventory
        const inventoryResponse = await fetch(`${API_BASE}/restaurant/inventory`);
        if (inventoryResponse.ok) {
            const inventory = await inventoryResponse.json();
            displayInventory(inventory);
        }
        
        // Fetch restaurant matches
        const matchesResponse = await fetch(`${API_BASE}/restaurant/matches`);
        if (matchesResponse.ok) {
            const matches = await matchesResponse.json();
            displayMatches(matches);
        }
    } catch (error) {
        console.error('Error refreshing dashboard:', error);
    }
}

// Display inventory
function displayInventory(inventory) {
    const container = document.getElementById('inventoryList');
    
    if (!inventory || inventory.length === 0) {
        container.innerHTML = '<div class="empty-state">No food items submitted yet</div>';
        return;
    }
    
    let html = '';
    inventory.forEach(item => {
        html += `
            <div class="inventory-item">
                <h3>${item.food_type || 'Unknown'}</h3>
                <p><strong>Available:</strong> ${item.available_quantity || 0}/${item.original_quantity || 0} units</p>
                <p><strong>Status:</strong> ${item.status || 'unknown'}</p>
            </div>
        `;
    });
    container.innerHTML = html;
}

// Display matches
function displayMatches(matches) {
    const container = document.getElementById('matchesList');
    
    if (!matches || matches.length === 0) {
        container.innerHTML = '<div class="empty-state">No matches yet</div>';
        return;
    }
    
    let html = '';
    matches.forEach(match => {
        html += `
            <div class="match-item">
                <h3>Match Found!</h3>
                <p><strong>Food:</strong> ${match.food_type || 'Unknown'}</p>
                <p><strong>NGO:</strong> ${match.ngo_name || 'N/A'}</p>
                <p><strong>Quantity:</strong> ${match.quantity || 0} units</p>
                <p><strong>Status:</strong> ${match.status || 'unknown'}</p>
            </div>
        `;
    });
    container.innerHTML = html;
}

// Initialize dashboard on load
document.addEventListener('DOMContentLoaded', function() {
    checkAuth().then(() => {
        if (currentUser) {
            refreshDashboard();
            // Auto-refresh every 30 seconds
            setInterval(refreshDashboard, 30000);
        }
    });
});

