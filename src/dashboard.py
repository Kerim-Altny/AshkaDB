import streamlit as st
import socket
import pandas as pd


HOST = '127.0.0.1'
PORT = 9999


def send_command(command, password_override=None):
    try:
        client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        client.settimeout(2) 
        client.connect((HOST, PORT))
        
        
        if password_override:
            pwd = password_override
        else:
            pwd = st.session_state.get('db_password', '')

      
        client.send(f"AUTH {pwd}\n".encode())
        auth_response = client.recv(4096).decode()
        
        if "ERROR" in auth_response:
            client.close()
            return "AUTH_ERROR"

      
        if command == "PING":
            client.close()
            return "PONG"

        client.send(f"{command}\n".encode())
        
        # Read Response
        response = ""
        while True:
            chunk = client.recv(4096).decode()
            if not chunk: break
            response += chunk
            if len(chunk) < 4096: break 
        
        client.close()
        return response.strip()
    except ConnectionRefusedError:
        return "CONNECTION_ERROR"
    except Exception as e:
        return f"ERROR: {str(e)}"


def fetch_data():
    raw_data = send_command("DUMP")
    if any(x in raw_data for x in ["ERROR", "AUTH_ERROR", "CONNECTION_ERROR"]):
        return []
    if "(nil)" in raw_data or "empty" in raw_data:
        return []
    
    lines = raw_data.split('\n')
    parsed_data = []
    for line in lines:
        if ":" in line:
            parts = line.split(':', 1)
            if len(parts) == 2:
                parsed_data.append({"Key": parts[0].strip(), "Value": parts[1].strip()})
    return parsed_data

st.set_page_config(page_title="AshkaDB Panel", layout="wide", page_icon="⚡")


if 'authenticated' not in st.session_state:
    st.session_state['authenticated'] = False
if 'db_password' not in st.session_state:
    st.session_state['db_password'] = ""

# ==========================================
# 🔒LOGIN WALL
# ==========================================
if not st.session_state['authenticated']:
    st.markdown("<h1 style='text-align: center;'>🔒 AshkaDB Secure Access</h1>", unsafe_allow_html=True)
    
    col1, col2, col3 = st.columns([1, 1, 1])
    with col2:
        with st.form("login_form"):
            password_input = st.text_input("Server Password", type="password")
            submitted = st.form_submit_button("Login to Console", use_container_width=True)
            
            if submitted:
                res = send_command("PING", password_override=password_input)
                
                if res == "PONG":
                    st.session_state['authenticated'] = True
                    st.session_state['db_password'] = password_input
                    st.success("Access Granted!")
                    st.rerun()
                elif res == "AUTH_ERROR":
                    st.error("❌ Wrong Password!")
                elif res == "CONNECTION_ERROR":
                    st.error("❌ Server is DOWN! Please start AshkaServer.exe")
                else:
                    st.error(f"Error: {res}")
    st.stop()

# ==========================================
# ⚡DASHBOARD
# ==========================================


with st.sidebar:
    st.title("⚡ AshkaDB")
    
    
    status = send_command("PING")
    if status == "PONG":
        st.success("🟢 Server Online")
    else:
        st.error("🔴 Server Offline")

    st.divider()
    
    if st.button("💾 Save Snapshot"):
        res = send_command("SAVE")
        if "OK" in res:
            st.toast("Database saved to disk!", icon="💾")
        else:
            st.error(res)
    
    st.divider()
    if st.button("🔒 Logout", type="primary"):
        st.session_state['authenticated'] = False
        st.session_state['db_password'] = ""
        st.rerun()


st.title("🚀 AshkaDB Management Console")


data_list = fetch_data()
df = pd.DataFrame(data_list)

col_left, col_right = st.columns([2, 3])


with col_left:
   
    tab_add, tab_get, tab_del = st.tabs(["➕ Add / Update", "🔍 Search (GET)", "🗑️ Delete"])
    
    
    with tab_add:
        with st.form("add_form", clear_on_submit=True):
            st.caption("Add a new key or update an existing one.")
            key = st.text_input("Key")
            val = st.text_input("Value")
            if st.form_submit_button("🚀 SET Data", use_container_width=True):
                if key and val:
                    res = send_command(f"SET {key} {val}")
                    if "OK" in res:
                        st.toast(f"Saved: {key}", icon="✅")
                        st.rerun()
                    else:
                        st.error(res)
                else:
                    st.warning("Both Key and Value are required.")

   
    with tab_get:
        st.caption("Retrieve a value by its key.")
        search_key = st.text_input("Key to Search")
        if st.button("🔍 GET Value", use_container_width=True):
            if search_key:
                res = send_command(f"GET {search_key}")
                if "(nil)" in res:
                    st.error(f"Key '{search_key}' not found!")
                elif "ERROR" in res:
                    st.error(res)
                else:
                    st.info(f"**Value:** {res}")
            else:
                st.warning("Enter a key to search.")

    with tab_del:
        with st.form("del_form", clear_on_submit=True):
            st.caption("Permanently remove a key.")
            del_key = st.text_input("Key to Delete")
            if st.form_submit_button("🗑️ DELETE Data", type="primary", use_container_width=True):
                if del_key:
                    res = send_command(f"DEL {del_key}")
                    if "OK" in res:
                        st.toast(f"Deleted: {del_key}", icon="🗑️")
                        st.rerun()
                    else:
                        st.error("Key not found!")
                else:
                    st.warning("Enter a key.")
                    
with col_right:
    st.subheader(f"📦 Stored Records ({len(data_list)})")
    
    if not data_list:
        st.info("Database is empty. Use the panel on the left to add data.")
    else:
        st.dataframe(
            df,
            use_container_width=True,
            height=500,
            column_config={
                "Key": st.column_config.TextColumn("Key (Unique ID)", width="medium"),
                "Value": st.column_config.TextColumn("Value", width="large"),
            },
            hide_index=True
        )