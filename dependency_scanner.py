import json
import sys

# The rule: Flag any package younger than 60 days.
SUSPICIOUS_AGE_THRESHOLD_DAYS = 60

def load_package_database(db_filepath="package_db.json"):
    """Loads the package age data from a JSON file."""
    try:
        with open(db_filepath, 'r') as f:
            return json.load(f)
    except FileNotFoundError:
        print(f"[X] FATAL ERROR: The database file '{db_filepath}' was not found.")
        sys.exit(1) # Exit the script if the database is missing
    except json.JSONDecodeError:
        print(f"[X] FATAL ERROR: The database file '{db_filepath}' is not a valid JSON file.")
        sys.exit(1)

def scan_requirements(filepath="requirements.txt", package_db={}):
    """Scans a file against the loaded package database."""
    print(f"[*] Starting scan of '{filepath}'...")
    found_suspicious = False

    try:
        with open(filepath, 'r') as f:
            for line in f:
                package_name = line.strip().split('==')[0]
                if not package_name or package_name.startswith('#'):
                    continue
                
                if package_name in package_db:
                    package_age = package_db[package_name].get("age_days", 9999)
                    
                    if package_age < SUSPICIOUS_AGE_THRESHOLD_DAYS:
                        print(f"[!] SUSPICIOUS: Package '{package_name}' is only {package_age} days old!")
                        found_suspicious = True

    except FileNotFoundError:
        print(f"[X] ERROR: The requirements file '{filepath}' was not found.")
        return

    print("\n[+] Scan complete.")
    if not found_suspicious:
        print("[+] No suspicious packages were detected.")

# --- Main execution ---
if __name__ == "__main__":
    package_database = load_package_database()
    scan_requirements(package_db=package_database)