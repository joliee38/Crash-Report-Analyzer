import tkinter as tk
from tkinter import ttk
from tkinter.scrolledtext import ScrolledText
from pathlib import Path


BG = "#0B1220"
PANEL = "#162235"
BORDER = "#334155"
TEXT = "#F8FAFC"
MUTED = "#94A3B8"
BLUE = "#38BDF8"
GREEN = "#4ADE80"
RED = "#FB7185"
YELLOW = "#FBBF24"


def configure_style(root):
    root.configure(bg=BG)

    style = ttk.Style(root)
    style.theme_use("clam")

    style.configure(
        "Treeview",
        background=PANEL,
        fieldbackground=PANEL,
        foreground=TEXT,
        rowheight=32,
        borderwidth=0,
        font=("Arial", 10)
    )

    style.configure(
        "Treeview.Heading",
        background=BORDER,
        foreground=TEXT,
        relief="flat",
        font=("Arial", 10, "bold")
    )

    style.map(
        "Treeview",
        background=[("selected", "#2563EB")],
        foreground=[("selected", "#FFFFFF")]
    )

    style.configure(
        "TNotebook",
        background=BG,
        borderwidth=0
    )

    style.configure(
        "TNotebook.Tab",
        background=PANEL,
        foreground=MUTED,
        padding=(16, 10)
    )

    style.map(
        "TNotebook.Tab",
        background=[("selected", "#2563EB")],
        foreground=[("selected", "#FFFFFF")]
    )

    style.configure(
        "TFrame",
        background=PANEL
    )


def make_table(parent, columns, height=5):
    container = tk.Frame(parent, bg=PANEL)
    container.pack(fill="both", expand=True)

    keys = [column[0] for column in columns]

    table = ttk.Treeview(
        container,
        columns=keys,
        show="headings",
        height=height,
        selectmode="browse"
    )

    for key, title, width in columns:
        table.heading(key, text=title)

        table.column(
            key,
            width=width,
            minwidth=60,
            anchor="center"
        )

    vertical = ttk.Scrollbar(
        container,
        orient="vertical",
        command=table.yview
    )

    horizontal = ttk.Scrollbar(
        container,
        orient="horizontal",
        command=table.xview
    )

    table.configure(
        yscrollcommand=vertical.set,
        xscrollcommand=horizontal.set
    )

    table.grid(row=0, column=0, sticky="nsew")
    vertical.grid(row=0, column=1, sticky="ns")
    horizontal.grid(row=1, column=0, sticky="ew")

    container.rowconfigure(0, weight=1)
    container.columnconfigure(0, weight=1)

    return table


def clear_table(table):
    table.delete(*table.get_children())


def format_score(value):
    if value is None:
        return "N/A"

    return f"{value:.2f}%"


class DashboardView:

    def __init__(self, parent):

        self.parent = parent
        self.crashes = {}
        self.summary = {}

        self.build_summary()

        self.panes = tk.PanedWindow(
            self.parent,
            orient="vertical",
            bg=BORDER,
            sashwidth=8,
            sashrelief="raised",
            showhandle=True
        )

        self.panes.pack(fill="both", expand=True)

        self.tab_area = tk.Frame(self.panes, bg=BG)
        self.detail_area = tk.Frame(self.panes, bg=PANEL)

        self.panes.add(self.tab_area, minsize=130)
        self.panes.add(self.detail_area, minsize=180)

        self.build_tabs()
        self.build_details()

    def build_summary(self):

        frame = tk.Frame(self.parent, bg=BG)
        frame.pack(fill="x", pady=(0, 15))

        cards = [
            ("total_crashes", "Total Crashes", BLUE),
            ("total_groups", "Crash Groups", "#A78BFA"),
            ("exact_duplicates", "Exact Duplicates", YELLOW),
            ("similar_crashes", "Similar Crashes", GREEN),
            ("skipped_count", "Skipped Files", RED)
        ]

        for index, (key, title, color) in enumerate(cards):

            frame.columnconfigure(index, weight=1)

            card = tk.Frame(
                frame,
                bg=PANEL,
                padx=15,
                pady=15
            )

            card.grid(
                row=0,
                column=index,
                sticky="nsew",
                padx=4
            )

            tk.Label(
                card,
                text=title,
                bg=PANEL,
                fg=MUTED,
                font=("Arial", 10)
            ).pack(anchor="w")

            value = tk.StringVar(value="0")

            tk.Label(
                card,
                textvariable=value,
                bg=PANEL,
                fg=color,
                font=("Arial", 26, "bold")
            ).pack(anchor="w")

            self.summary[key] = value

    def build_tabs(self):

        self.notebook = ttk.Notebook(self.tab_area)

        self.notebook.pack(
            fill="both",
            expand=True,
            pady=(0, 12)
        )

        self.crash_tab = ttk.Frame(self.notebook)
        self.group_tab = ttk.Frame(self.notebook)
        self.skipped_tab = ttk.Frame(self.notebook)
        self.search_tab = ttk.Frame(self.notebook)

        self.notebook.add(
            self.crash_tab, text="Crash Reports"
        )

        self.notebook.add(
            self.group_tab, text="Crash Groups"
        )

        self.notebook.add(
            self.skipped_tab, text="Skipped Files"
        )

        self.notebook.add(
            self.search_tab, text="Search Results"
        )

        self.crash_table = make_table(
            self.crash_tab,
            [
                ("id", "ID", 55),
                ("application", "Application", 170),
                ("signal", "Signal", 100),
                ("group", "Group", 65),
                ("lcs", "LCS", 90),
                ("edit", "Levenshtein", 110),
                ("status", "Status", 180)
            ]
        )

        self.crash_table.bind(
            "<<TreeviewSelect>>",
            self.on_crash_selected
        )

        self.group_table = make_table(
            self.group_tab,
            [
                ("group", "Group", 100),
                ("count", "Total Crashes", 130),
                ("application", "Application", 200),
                ("signal", "Signal", 120),
                ("members", "Crash IDs", 200)
            ]
        )

        self.skipped_table = make_table(
            self.skipped_tab,
            [
                ("number", "#", 60),
                ("filename", "Skipped File", 650)
            ]
        )

        self.search_table = make_table(
            self.search_tab,
            [
                ("file", "File", 220),
                ("line", "Line", 70),
                ("text", "Matching Text", 500)
            ]
        )

        self.tab_message = tk.StringVar(
            value="No crash reports loaded."
        )

        tk.Label(
            self.tab_area,
            textvariable=self.tab_message,
            bg=BG,
            fg=MUTED,
            anchor="w"
        ).pack(fill="x")

    def build_details(self):

        frame = tk.Frame(
            self.detail_area,
            bg=PANEL,
            padx=15,
            pady=12
        )

        frame.pack(
            fill="both",
            expand=True,
            pady=(8, 0)
        )

        tk.Label(
            frame,
            text="CRASH DETAILS",
            bg=PANEL,
            fg=BLUE,
            font=("Arial", 14, "bold")
        ).pack(anchor="w")

        self.details = ScrolledText(
            frame,
            height=5,
            bg=PANEL,
            fg=TEXT,
            font=("Arial", 10),
            wrap="word",
            relief="flat",
            padx=5,
            pady=8
        )

        self.details.pack(fill="x")

        self.details.tag_configure(
            "heading",
            foreground=BLUE,
            font=("Arial", 10, "bold")
        )

        self.details.tag_configure(
            "cause",
            foreground=YELLOW
        )

        self.details.tag_configure(
            "recommendation",
            foreground=GREEN
        )

        tk.Label(
            frame,
            text="STACK TRACE",
            bg=PANEL,
            fg=BLUE,
            font=("Arial", 12, "bold")
        ).pack(anchor="w", pady=(10, 5))

        self.stack_table = make_table(
            frame,
            [
                ("frame", "Frame", 65),
                ("address", "Address", 150),
                ("function", "Function", 180),
                ("file", "Source File", 180),
                ("line", "Line", 70)
            ],
            height=4
        )

        self.show_details(None)

    def load_report(self, report):

        clear_table(self.crash_table)
        clear_table(self.group_table)
        clear_table(self.skipped_table)
        clear_table(self.search_table)

        self.crashes.clear()

        crashes = report.get("crashes", [])
        skipped = report.get("skipped", [])

        for key, variable in self.summary.items():
            variable.set(str(report.get(key, 0)))

        self.summary["skipped_count"].set(
            str(len(skipped))
        )

        groups = {}

        for crash in crashes:

            crash_id = str(crash["id"])

            self.crashes[crash_id] = crash

            self.crash_table.insert(
                "",
                "end",
                iid=crash_id,
                values=(
                    crash_id,
                    crash.get("application", "Unknown"),
                    crash.get("signal", "Unknown"),
                    crash.get("group_id", 0),
                    format_score(
                        crash.get("lcs_similarity")
                    ),
                    format_score(
                        crash.get("levenshtein_similarity")
                    ),
                    crash.get("status", "")
                )
            )

            group_id = crash.get("group_id", 0)

            groups.setdefault(
                group_id, []
            ).append(crash)

        for group_id, members in sorted(groups.items()):

            first = members[0]

            member_ids = ", ".join(
                str(crash["id"])
                for crash in members
            )

            self.group_table.insert(
                "",
                "end",
                values=(
                    group_id,
                    len(members),
                    first.get("application", "Unknown"),
                    first.get("signal", "Unknown"),
                    member_ids
                )
            )

        for index, filename in enumerate(skipped, 1):

            self.skipped_table.insert(
                "",
                "end",
                values=(index, filename)
            )

        self.notebook.select(self.crash_tab)

        self.show_details(None)

        if crashes:

            first_id = str(crashes[0]["id"])

            self.crash_table.selection_set(first_id)
            self.crash_table.focus(first_id)
            self.crash_table.see(first_id)

            self.show_details(crashes[0])

            self.tab_message.set(
                f"{len(crashes)} crashes loaded | "
                f"{len(skipped)} skipped files"
            )

        else:

            self.tab_message.set(
                "No valid crash reports found."
            )

    def on_crash_selected(self, event=None):

        selected = self.crash_table.selection()

        if selected:

            crash = self.crashes.get(selected[0])

            self.show_details(crash)

    def show_details(self, crash):

        self.details.configure(state="normal")
        self.details.delete("1.0", "end")

        clear_table(self.stack_table)

        if crash is None:

            self.details.insert(
                "end",
                "Select a crash report to view its details."
            )

        else:

            filename = Path(
                crash.get("filename", "Unknown")
            ).name

            self.details.insert(
                "end",
                f"File: {filename}\n",
                "heading"
            )

            self.details.insert(
                "end",
                f"PID: {crash.get('pid') or 'Unknown'}"
                f"  |  Signal: "
                f"{crash.get('signal', 'Unknown')}\n"
            )

            self.details.insert(
                "end",
                f"Error: {crash.get('error_type', '')}\n"
            )

            self.details.insert(
                "end",
                f"Message: {crash.get('error_message', '')}\n\n"
            )

            self.details.insert(
                "end",
                "Probable Cause: ",
                "heading"
            )

            self.details.insert(
                "end",
                crash.get("probable_cause", "") + "\n",
                "cause"
            )

            self.details.insert(
                "end",
                "Recommendation: ",
                "heading"
            )

            self.details.insert(
                "end",
                crash.get("recommendation", "") + "\n",
                "recommendation"
            )

            self.details.insert(
                "end",
                "LCS Similarity: "
                + format_score(
                    crash.get("lcs_similarity")
                )
                + "  |  Levenshtein: "
                + format_score(
                    crash.get("levenshtein_similarity")
                )
            )

            frames = crash.get("stack_trace", [])

            for frame in frames:

                self.stack_table.insert(
                    "",
                    "end",
                    values=(
                        frame.get("frame_number", ""),
                        frame.get("address", ""),
                        frame.get("function", "Unknown"),
                        frame.get("file") or "Unknown",
                        frame.get("line_number") or "N/A"
                    )
                )

            if not frames:

                self.details.insert(
                    "end",
                    "\nNo stack trace available."
                )

        self.details.configure(state="disabled")

    def show_search_results(self, data):

        clear_table(self.search_table)

        results = data.get("results", [])

        for result in results:

            self.search_table.insert(
                "",
                "end",
                values=(
                    result.get("file", ""),
                    result.get("line", ""),
                    result.get("text", "")
                )
            )

        self.notebook.select(self.search_tab)

        if results:

            self.tab_message.set(
                f"KMP Search: {len(results)} matching lines"
            )

        else:

            self.tab_message.set(
                "No matching crash reports found."
            )
            