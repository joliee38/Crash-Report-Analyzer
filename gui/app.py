from ai_agent import explain_selected_crash
import tkinter as tk
import threading
import queue

from tkinter import filedialog, messagebox
from pathlib import Path

from views import (
    DashboardView,
    configure_style,
    BG,
    PANEL,
    TEXT,
    MUTED,
    BLUE,
    GREEN
)

from core_bridge import (
    analyze_files,
    search_files,
    export_report
)


ROOT_DIR = Path(__file__).resolve().parent.parent


class CrashAnalyzerApp:

    # Initialize the application
    def __init__(self, root):

        self.root = root

        self.root.title("Crash Report Analyzer")

        width = min(1200, self.root.winfo_screenwidth() - 50)
        height = min(850, self.root.winfo_screenheight() - 100)
        self.root.geometry(f"{width}x{height}")
        self.root.minsize(850, 650)

        configure_style(root)

        # Initialize application data
        self.selected_files = []
        self.analyzed_files = []
        self.current_report = None
        self.busy = False

        self.result_queue = queue.Queue()

        # Initialize status messages
        self.status = tk.StringVar(
            value="Ready | Select crash files to begin"
        )

        self.file_status = tk.StringVar(
            value="No files selected"
        )

        self.search_keyword = tk.StringVar(
            value="SIGSEGV"
        )

        self.buttons = []

        # Build the main interface
        self.build_header()
        self.build_toolbar()
        self.build_statusbar()
        self.build_dashboard()

        self.root.after(
            100,
            self.check_results
        )

    # Create the application header
    def build_header(self):

        header = tk.Frame(
            self.root,
            bg=BG,
            padx=20,
            pady=15
        )

        header.pack(fill="x")

        self.make_button(
            header,
            "Explain with AI",
            lambda: explain_selected_crash(self)
        ).pack(side="right", anchor="n", padx=4)


        tk.Label(
            header,
            text="CRASH REPORT ANALYZER",
            bg=BG,
            fg=BLUE,
            font=("Arial", 23, "bold")
        ).pack(anchor="w")

        tk.Label(
            header,
            text="System Diagnostics & Crash Intelligence",
            bg=BG,
            fg=MUTED,
            font=("Arial", 11)
        ).pack(anchor="w", pady=(4, 0))

        tk.Label(
            header,
            text="LCS | FNV-1a | KMP | Levenshtein | Aho-Corasick",
            bg=BG,
            fg=GREEN,
            font=("Arial", 10)
        ).pack(anchor="w", pady=(6, 0))

    # Create reusable buttons
    def make_button(self, parent, title, command):

        button = tk.Button(
            parent,
            text=title,
            command=command,
            bg="#2563EB",
            fg="#FFFFFF",
            activebackground="#1D4ED8",
            activeforeground="#FFFFFF",
            disabledforeground=MUTED,
            relief="flat",
            cursor="hand2",
            padx=13,
            pady=9,
            font=("Arial", 10, "bold")
        )

        self.buttons.append(button)

        return button

    # Create the toolbar and its buttons
    def build_toolbar(self):

        toolbar = tk.Frame(
            self.root,
            bg=PANEL,
            padx=12,
            pady=10
        )

        toolbar.pack(fill="x", padx=20)

        self.make_button(
            toolbar,
            "Open Files",
            self.open_files
        ).pack(side="left", padx=4)

        self.make_button(
            toolbar,
            "Analyze",
            self.analyze
        ).pack(side="left", padx=4)

        self.make_button(
            toolbar,
            "Export",
            self.export
        ).pack(side="left", padx=4)

        self.make_button(
            toolbar,
            "Clear",
            self.clear
        ).pack(side="left", padx=4)

        self.make_button(
            toolbar,
            "Search",
            self.search
        ).pack(side="right", padx=4)

        self.search_entry = tk.Entry(
            toolbar,
            textvariable=self.search_keyword,
            bg=BG,
            fg=TEXT,
            insertbackground=TEXT,
            relief="flat",
            font=("Arial", 11),
            width=20
        )

        self.search_entry.pack(
            side="right",
            ipady=9,
            padx=4
        )

        # Allow searching by pressing Enter
        self.search_entry.bind(
            "<Return>",
            lambda event: self.search()
        )

        tk.Label(
            self.root,
            textvariable=self.file_status,
            bg=BG,
            fg=MUTED,
            anchor="w",
            padx=20,
            pady=6
        ).pack(fill="x")

    # Create the dashboard area
    def build_dashboard(self):

        content = tk.Frame(
            self.root,
            bg=BG
        )

        content.pack(
            fill="both",
            expand=True,
            padx=20,
            pady=10
        )

        self.dashboard = DashboardView(content)

    # Create the bottom status bar
    def build_statusbar(self):

        bar = tk.Label(
            self.root,
            textvariable=self.status,
            bg=PANEL,
            fg=MUTED,
            anchor="w",
            padx=15,
            pady=8
        )

        bar.pack(
            side="bottom",
            fill="x"
        )

    # Enable or disable buttons during operations
    def set_busy(self, busy):

        self.busy = busy

        state = "disabled" if busy else "normal"

        for button in self.buttons:
            button.configure(state=state)

        self.search_entry.configure(state=state)

        self.root.configure(
            cursor="watch" if busy else ""
        )

    # Run long operations in a background thread
    def run_task(self, task, callback, message):

        if self.busy:
            return

        self.set_busy(True)

        self.status.set(message)

        def worker():

            try:

                result = task()

                self.result_queue.put(
                    (callback, result, None)
                )

            except Exception as error:

                self.result_queue.put(
                    (callback, None, str(error))
                )

        thread = threading.Thread(
            target=worker,
            daemon=True
        )

        try:

            thread.start()

        except RuntimeError as error:

            self.set_busy(False)

            messagebox.showerror(
                "Thread Error",
                str(error)
            )

    # Check for completed background tasks
    def check_results(self):

        try:

            callback, result, error = (
                self.result_queue.get_nowait()
            )

        except queue.Empty:

            pass

        else:

            self.set_busy(False)

            if error:

                self.status.set("Operation failed.")

                messagebox.showerror(
                    "Crash Analyzer Error",
                    error
                )

            else:

                try:

                    callback(result)

                except Exception as error:

                    self.status.set(
                        "Unable to display results."
                    )

                    messagebox.showerror(
                        "Display Error",
                        str(error)
                    )

        self.root.after(
            100,
            self.check_results
        )

    # Open the file selection dialog
    def open_files(self):

        if self.busy:
            return

        files = filedialog.askopenfilenames(
            title="Select Crash Reports",
            initialdir=str(ROOT_DIR / "samples"),
            filetypes=[
                ("Crash Logs", "*.log"),
                ("Text Files", "*.txt"),
                ("All Files", "*.*")
            ]
        )

        if not files:
            return

        # Save selected files
        self.selected_files = list(files)

        self.analyzed_files = []
        self.current_report = None

        self.dashboard.load_report({
            "crashes": [],
            "skipped": []
        })

        self.file_status.set(
            f"{len(self.selected_files)} files selected"
        )

        self.dashboard.tab_message.set(
            "Files selected. Click Analyze to begin."
        )

        self.status.set(
            "Files selected successfully."
        )

    # Start crash report analysis
    def analyze(self):

        if self.busy:
            return

        if not self.selected_files:

            messagebox.showwarning(
                "Analyze",
                "Please select crash files first."
            )

            return

        files = self.selected_files.copy()

        self.current_report = None
        self.analyzed_files = []

        self.dashboard.load_report({
            "crashes": [],
            "skipped": []
        })

        # Handle analysis results
        def finished(data):

            self.show_analysis(data, files)

        self.run_task(
            lambda: analyze_files(files),
            finished,
            "Analyzing crash reports using C Core..."
        )

    # Display analysis results
    def show_analysis(self, data, files):

        self.dashboard.load_report(data)

        self.current_report = data

        self.analyzed_files = files

        total = data.get("total_crashes", 0)

        skipped = len(
            data.get("skipped", [])
        )

        self.status.set(
            f"Analysis completed | "
            f"{total} crashes | "
            f"{skipped} skipped"
        )

        if total == 0:

            messagebox.showwarning(
                "Analysis",
                "No valid crash reports found."
            )

    # Search crash files using KMP
    def search(self):

        if self.busy:
            return

        if not self.selected_files:

            messagebox.showwarning(
                "Search",
                "Please select crash files first."
            )

            return

        keyword = self.search_keyword.get()

        if not keyword.strip():

            messagebox.showwarning(
                "Search",
                "Please enter a search keyword."
            )

            return

        files = self.selected_files.copy()

        self.run_task(
            lambda: search_files(keyword, files),
            self.show_search,
            f"Searching for {keyword} using KMP..."
        )

    # Display search results
    def show_search(self, data):

        self.dashboard.show_search_results(data)

        count = data.get("matching_lines", 0)

        skipped = data.get("skipped", [])

        self.status.set(
            f"KMP Search completed | "
            f"{count} matching lines | "
            f"{len(skipped)} unreadable files"
        )

        if skipped:

            messagebox.showwarning(
                "Search Warning",
                "Some files could not be searched:\n"
                + "\n".join(skipped)
            )

    # Export the analysis report
    def export(self):

        if self.busy:
            return

        if (
            self.current_report is None
            or not self.current_report.get("crashes")
        ):

            messagebox.showwarning(
                "Export",
                "Analyze valid crash reports first."
            )

            return

        filename = filedialog.asksaveasfilename(
            title="Export Crash Report",
            initialdir=str(ROOT_DIR / "reports"),
            initialfile="crash_report.json",
            defaultextension=".json",
            filetypes=[
                ("JSON Report", "*.json"),
                ("CSV Report", "*.csv"),
                ("Text Report", "*.txt")
            ]
        )

        if not filename:
            return

        file_format = (
            Path(filename).suffix.lower().lstrip(".")
        )

        if file_format not in ("json", "csv", "txt"):

            messagebox.showerror(
                "Export",
                "Choose JSON, CSV or TXT format."
            )

            return

        files = self.analyzed_files.copy()

        self.run_task(
            lambda: export_report(
                files,
                file_format,
                filename
            ),
            self.export_finished,
            f"Exporting {file_format.upper()} report..."
        )

    # Display export confirmation
    def export_finished(self, path):

        self.status.set(
            f"Report exported: {path.name}"
        )

        messagebox.showinfo(
            "Export Successful",
            f"Report saved successfully:\n{path}"
        )

    # Clear all selected files and results
    def clear(self):

        if self.busy:
            return

        self.selected_files = []
        self.analyzed_files = []
        self.current_report = None

        self.search_keyword.set("")

        self.dashboard.load_report({
            "crashes": [],
            "skipped": []
        })

        self.dashboard.tab_message.set(
            "No crash reports loaded."
        )

        self.file_status.set(
            "No files selected"
        )

        self.status.set(
            "Ready | Select crash files to begin"
        )


# Start the application
if __name__ == "__main__":

    root = tk.Tk()

    app = CrashAnalyzerApp(root)

    root.mainloop()
