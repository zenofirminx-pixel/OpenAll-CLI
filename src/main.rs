mod commands;

use clap::{Parser, Subcommand};

#[derive(Parser)]
#[command(name="openall", version, about="OpenAll CLI — fast, practical system and developer toolbox", long_about=None)]
struct Cli {
    #[command(subcommand)]
    command: Option<Command>,
}

#[derive(Subcommand)]
enum Command {
    /// Run real checks on the current environment
    Doctor,
    /// Display operating-system and hardware information
    Sysinfo,
    /// Find files and directories by name
    Find {
        name: String,
        #[arg(default_value = ".")]
        path: String,
    },
    /// Search text inside files
    Search {
        pattern: String,
        #[arg(default_value = ".")]
        path: String,
    },
    /// Show listening network ports (best effort, OS-dependent)
    Ports,
    /// List running processes
    Process,
    /// Calculate a file checksum
    Hash { algorithm: String, file: String },
    /// Create or extract archives
    Archive {
        #[command(subcommand)]
        action: ArchiveAction,
    },
    /// Start a local static HTTP file server
    Serve {
        #[arg(default_value = ".")]
        path: String,
        #[arg(short, long, default_value_t = 8000)]
        port: u16,
    },
    /// Download a file over HTTPS/HTTP
    Download {
        url: String,
        #[arg(short, long)]
        output: Option<String>,
    },
    /// Format or validate JSON
    Json {
        #[command(subcommand)]
        action: JsonAction,
    },
    /// Encode or decode Base64
    Base64 {
        #[command(subcommand)]
        action: Base64Action,
    },
    /// Check network connectivity
    Network,
    /// Clean temporary files created by OpenAll (safe scope only)
    Clean {
        #[arg(long)]
        temp: bool,
        #[arg(long)]
        yes: bool,
    },
    /// Create a starter project
    Project {
        #[command(subcommand)]
        action: ProjectAction,
    },
    /// Check for a newer GitHub release
    Update,
    /// Show command help
    Help,
}

#[derive(Subcommand)]
enum ArchiveAction {
    Zip {
        output: String,
        files: Vec<String>,
    },
    Unzip {
        archive: String,
        #[arg(short, long, default_value = ".")]
        destination: String,
    },
    Targz {
        output: String,
        files: Vec<String>,
    },
    Untargz {
        archive: String,
        #[arg(short, long, default_value = ".")]
        destination: String,
    },
}
#[derive(Subcommand)]
enum JsonAction {
    Format { file: String },
    Validate { file: String },
}
#[derive(Subcommand)]
enum Base64Action {
    Encode { text: String },
    Decode { text: String },
}
#[derive(Subcommand)]
enum ProjectAction {
    Init {
        name: String,
        #[arg(short, long, default_value = "generic")]
        template: String,
    },
}

fn main() {
    let cli = Cli::parse();
    let result = match cli.command {
        None | Some(Command::Help) => {
            use clap::CommandFactory;
            Cli::command().print_help().map_err(Into::into)
        }
        Some(Command::Doctor) => commands::doctor(),
        Some(Command::Sysinfo) => commands::sysinfo(),
        Some(Command::Find { name, path }) => commands::find(&name, &path),
        Some(Command::Search { pattern, path }) => commands::search(&pattern, &path),
        Some(Command::Ports) => commands::ports(),
        Some(Command::Process) => commands::processes(),
        Some(Command::Hash { algorithm, file }) => commands::hash(&algorithm, &file),
        Some(Command::Archive { action }) => match action {
            ArchiveAction::Zip { output, files } => commands::zip_files(&output, &files),
            ArchiveAction::Unzip {
                archive,
                destination,
            } => commands::unzip_file(&archive, &destination),
            ArchiveAction::Targz { output, files } => commands::targz_files(&output, &files),
            ArchiveAction::Untargz {
                archive,
                destination,
            } => commands::untargz_file(&archive, &destination),
        },
        Some(Command::Serve { path, port }) => commands::serve(&path, port),
        Some(Command::Download { url, output }) => commands::download(&url, output.as_deref()),
        Some(Command::Json { action }) => match action {
            JsonAction::Format { file } => commands::json_format(&file),
            JsonAction::Validate { file } => commands::json_validate(&file),
        },
        Some(Command::Base64 { action }) => match action {
            Base64Action::Encode { text } => commands::base64_encode(&text),
            Base64Action::Decode { text } => commands::base64_decode(&text),
        },
        Some(Command::Network) => commands::network(),
        Some(Command::Clean { temp, yes }) => commands::clean(temp, yes),
        Some(Command::Project { action }) => match action {
            ProjectAction::Init { name, template } => commands::project_init(&name, &template),
        },
        Some(Command::Update) => commands::update(),
    };
    if let Err(e) = result {
        eprintln!("openall: error: {e}");
        std::process::exit(1);
    }
}
