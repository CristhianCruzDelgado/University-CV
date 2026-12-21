import type { AcademicYear, Subject } from './types';

/** Subjects of every year, in the order the year columns show them. */

/** First year */
/** First semester */

const fundamentalsOfComputerScience: Subject = {
  id: '111',
  name: 'Fundamentals of Computer Science',
  description: 'Basics of OS, programming, networks and databases. Linux environments and C++ introduction.',
  projects: [
    {
      title: 'Coursework on virtual machines, with GitHub, C++, CMake and Doxygen',
      summary: 'Bash commands and C++ exercises on Jutge, Exercism and other platforms. Google style guide.',
      tools: ['C++', 'Bash', 'Make', 'CMake', 'Doxygen', 'Catch2', 'Git', 'GitHub Classroom', 'Visual Studio Code', 'Jutge.org', 'Exercism'],
      partialTools: { 'Bash': 1, 'Make': 4, 'CMake': 4, 'Doxygen': 2, 'Catch2': 1, 'Git': 2, 'GitHub Classroom': 3, 'Visual Studio Code': 4 },
      parts: 6,
      directories: [
        { path: 'assets/projects/fundamentals-of-computer-science/labs/23-24-ib-p07-iterations' },
        { path: 'assets/projects/fundamentals-of-computer-science/labs/23-24-ib-p08-functions' },
        { path: 'assets/projects/fundamentals-of-computer-science/labs/23-24-ib-p09-functions-cmake-constexpr' },
        { path: 'assets/projects/fundamentals-of-computer-science/labs/23-24-ib-p10-string-array-vector' },
        { path: 'assets/projects/fundamentals-of-computer-science/labs/23-24-ib-p11-files' },
        { path: 'assets/projects/fundamentals-of-computer-science/labs/23-24-ib-p12-intro-oop' },
      ],
    },
  ],
};

const algebra: Subject = {
  id: '112',
  name: 'Algebra',
  description: 'Propositional logic, sets and Boolean algebra, matrices and linear systems, vector spaces, diagonalization, Euclidean spaces, inner product and norm.',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const calculus: Subject = {
  id: '113',
  name: 'Calculus',
  description: 'Limits and continuity. Differentiability and integration.',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const physicalFoundationsOfEngineering: Subject = {
  id: '114',
  name: 'Physical Foundations of Engineering',
  description: 'Classical and modern physics. Signal theory: direct and alternating current, electric and magnetic fields. Semiconductors.',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
    {
      title: 'Lab sessions in pairs',
      summary: 'Laboratory work: digital multimeter and oscilloscope.',
      tools: ['Digital multimeter', 'Oscilloscope'],
    },
  ],
};

const businessOrganization: Subject = {
  id: '115',
  name: 'Business Organization',
  description: 'The firm and its environment. Finance, production and marketing.',
  projects: [
    {
      title: 'Project in a group of 6',
      summary: 'Aula Empresarial: a business model built from scratch, applying the theory of the subject.',
      files: [{ path: 'assets/projects/business-organization/project/aula-empresarial-business-plan.pdf' }],
    },
  ],
};

/** Second semester */

const algorithmsAndDataStructure: Subject = {
  id: '121',
  name: 'Algorithms and Data Structure',
  description: 'Algorithms on vectors, matrices, singly and doubly linked lists, stacks and queues. Recursion.',
  projects: [
    {
      title: 'Coursework, with Visual Studio Code',
      summary: 'C++ class design to model the data structures.',
      tools: ['C++', 'Make', 'Visual Studio Code'],
      parts: 6,
      directories: [
        { path: 'assets/projects/algorithms-and-data-structure/labs/23-24-ayed-p01-rationals' },
        { path: 'assets/projects/algorithms-and-data-structure/labs/23-24-ayed-p02-vector-matrix' },
        { path: 'assets/projects/algorithms-and-data-structure/labs/23-24-ayed-p03-polynomial' },
        { path: 'assets/projects/algorithms-and-data-structure/labs/23-24-ayed-p04-sll-polynomial' },
        { path: 'assets/projects/algorithms-and-data-structure/labs/23-24-ayed-p05-stack-queue' },
        { path: 'assets/projects/algorithms-and-data-structure/labs/23-24-ayed-p06-maze' },
      ],
    },
  ],
};

const computerPrinciples: Subject = {
  id: '122',
  name: 'Computer Principles',
  description: 'Number and character representation. Instructions, machine and assembly language. Von Neumann architecture: buses, memory, I/O, ALU and CU.',
  projects: [
    {
      title: 'Coursework, with QtSpim in MIPS32 assembly',
      summary: 'MIPS32 programs and subroutines.',
      tools: ['MIPS32 assembly', 'QtSpim'],
      parts: 8,
      directories: [
        { path: 'assets/projects/computer-principles/labs/23-24-pc-lab-sessions' },
        { path: 'assets/projects/computer-principles/labs/23-24-pc-tutored-exercises' },
      ],
    },
  ],
};

const optimization: Subject = {
  id: '123',
  name: 'Optimization',
  description: 'Linear programming and graphs.',
  projects: [
    {
      title: 'Coursework: combinatorics with WolframAlpha and linear programming with OR-Tools',
      summary: 'Combinatorics with WolframAlpha: no content recorded. Linear programming: a Google Colab notebook that models problems in Python with OR-Tools and solves them with GLOP, among them bounded, unbounded and infeasible problems, an assignment problem and a transport problem.',
      tools: ['WolframAlpha', 'Python', 'Google OR-Tools', 'Google Colab'],
      partialTools: { 'WolframAlpha': 1, 'Python': 1, 'Google OR-Tools': 1, 'Google Colab': 1 },
      parts: 2,
      files: [{ path: 'assets/projects/optimization/labs/p02-linear-programming.ipynb' }],
    },
    {
      title: 'Coursework: digital representation of graphs, with C++',
      summary: 'Completion of C++ programs that solve graph problems: Kruskal and PDM.',
      tools: ['C++', 'Make'],
      directories: [{ path: 'assets/projects/optimization/labs/23-24-opt-graphs' }],
    },
  ],
};

const electronicAndDigitalSystems: Subject = {
  id: '124',
  name: 'Electronic and Digital Systems',
  description: 'Logic gates, multiplexers and encoders. Combinational and sequential systems. Arithmetic circuits: addition and subtraction.',
  projects: [
    {
      title: 'Coursework: programs with Vivado in VHDL, on a Nexys A7 board and with GTKWave',
      summary: 'Simulation of logic functions and of a random counter, also run on a development board based on a Xilinx Artix-7 FPGA.',
      tools: ['VHDL', 'Vivado', 'GTKWave', 'Digilent Nexys A7'],
      partialTools: { 'GTKWave': 1, 'Digilent Nexys A7': 1 },
      parts: 2,
      files: [
        { path: 'assets/projects/electronic-and-digital-systems/labs/23-24-sed-logic-functions/logic-functions-report.pdf' },
        { path: 'assets/projects/electronic-and-digital-systems/labs/23-24-sed-random-counter/random-counter-report.pdf' },
        { path: 'assets/projects/electronic-and-digital-systems/labs/23-24-sed-random-counter/random-counter-nexys-a7-demo.mp4' },
      ],
      directories: [
        { path: 'assets/projects/electronic-and-digital-systems/labs/23-24-sed-logic-functions' },
        { path: 'assets/projects/electronic-and-digital-systems/labs/23-24-sed-random-counter' },
      ],
    },
  ],
};

const engineeringGraphics: Subject = {
  id: '125',
  name: 'Engineering Graphics',
  description: 'Technical drawing, standardization, orthographic views, sections, dimensioning and descriptive geometry (dihedral and dimensioned projection), covering project drawings, assemblies, part drawings, technical diagrams and CAD.',
  projects: [
    {
      title: 'Coursework, with various applications: Autodesk, Blender, Polycam ...',
      summary: 'Introduction to 3D modelling, custom 3D design and graphics challenges.',
      tools: ['Autodesk Fusion 360', 'Blender', 'Polycam'],
      partialTools: { 'Blender': 2, 'Polycam': 1 },
      parts: 3,
      files: [
        { path: 'assets/projects/engineering-graphics/labs/point-clouds-and-3d-meshes-report.pdf' },
        { path: 'assets/projects/engineering-graphics/labs/custom-3d-design-report.pdf' },
        { path: 'assets/projects/engineering-graphics/labs/graphics-challenges-report.pdf' },
      ],
      directories: [{ path: 'assets/projects/engineering-graphics/labs/23-24-eg-3d-models' }],
    },
    {
      title: 'Project in a group of 6',
      summary: 'Virtual tour of an engineering project.',
      tools: ['Autodesk Revit', 'Blender'],
      files: [
        { path: 'assets/projects/engineering-graphics/project/engineering-project-virtual-tour-report.pdf' },
        { path: 'assets/projects/engineering-graphics/project/architectural-space.rvt' },
      ],
    },
  ],
};

/** Second year */
/** First semester */

const statistics: Subject = {
  id: '211',
  name: 'Statistics',
  description: 'Descriptive statistics in one and two variables. Random variables: multidimensional variables and discrete and continuous probability distributions. Statistical inference.',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
    {
      title: 'Weekly practices in R',
      summary: 'No content recorded.',
      tools: ['R'],
    },
  ],
};

const computabilityAndAlgorithmics: Subject = {
  id: '212',
  name: 'Computability and Algorithmics',
  description: 'Alphabets, strings and languages. Finite automata, context-free grammars and Turing machines. Algorithm analysis.',
  projects: [
    {
      title: 'Coursework with Regex101, Regexper and JFLAP: regular expressions, automata, grammars and Turing machines',
      summary: 'Regular expressions, design and simulation of deterministic and non-deterministic finite automata, design and simplification of grammars, and Turing machines.',
      tools: ['Regex101', 'Regexper', 'JFLAP'],
      partialTools: { 'Regex101': 1, 'Regexper': 1, 'JFLAP': 3 },
      parts: 4,
      directories: [
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p03-regular-expressions' },
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p05-finite-automata' },
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p07-grammars' },
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p09-turing-machines' },
      ],
    },
    {
      title: 'Coursework in C++: strings, regular expressions, automata and grammars',
      summary: 'Classes for alphabets, strings and languages, a C++ code analyser built on regular expressions, a finite automaton simulator and a grammar to Chomsky Normal Form converter.',
      tools: ['C++', 'Make'],
      parts: 4,
      directories: [
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p02-strings' },
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p04-regex' },
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p06-finite-automaton' },
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p08-grammar' },
      ],
    },
    {
      title: 'Coursework in C++: greedy and divide-and-conquer algorithms',
      summary: 'Euclidean minimum spanning tree of a set of points with a greedy algorithm, and convex hull with QuickHull by divide and conquer, both exported to Graphviz.',
      tools: ['C++', 'Make', 'Graphviz'],
      parts: 2,
      directories: [
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p11-greedy' },
        { path: 'assets/projects/computability-and-algorithmics/labs/24-25-cya-p12-divide-and-conquer' },
      ],
    },
  ],
};

const computerStructure: Subject = {
  id: '213',
  name: 'Computer Structure',
  description: 'Internal structure of the computer and its functional units: memory and I/O, ALU and CU.',
  projects: [
    {
      title: '4-bit ALU in Verilog',
      summary: 'Arithmetic logic unit with eight operations and zero, carry and sign flags, built from adders, logic cells and multiplexers, and checked by an automatic testbench.',
      tools: ['Verilog', 'Icarus Verilog'],
      directories: [{ path: 'assets/projects/computer-structure/labs/24-25-ec-p01-alu' }],
    },
    {
      title: 'Single-cycle microcontroller in Verilog',
      summary: 'Datapath with register file, ALU, program counter and program memory, simulated with Icarus Verilog and GTKWave.',
      tools: ['Verilog', 'Icarus Verilog', 'GTKWave'],
      files: [{ path: 'assets/projects/computer-structure/labs/24-25-ec-p02-cpu/microcontroller-simulation-gtkwave.png' }],
      directories: [{ path: 'assets/projects/computer-structure/labs/24-25-ec-p02-cpu' }],
    },
  ],
};

const operatingSystems: Subject = {
  id: '214',
  name: 'Operating Systems',
  description: 'Management of processes, memory and storage.',
  projects: [
    {
      title: 'Bash project: infosession',
      summary: 'Script that shows the sessions and processes of the system, with filters by user, directory and terminal, and sorting options. Four versions show its evolution.',
      tools: ['Bash', 'Linux'],
      directories: [{ path: 'assets/projects/operating-systems/labs/24-25-so-infosession' }],
    },
    {
      title: 'C++ project: docserver',
      summary: 'Document server in four versions: reading files with memory mapping, serving them over TCP sockets, a configurable port and base directory, and running programs with pipes and child processes.',
      tools: ['C++', 'Make', 'Linux system calls', 'TCP sockets'],
      directories: [{ path: 'assets/projects/operating-systems/labs/24-25-so-docserver' }],
    },
  ],
};

const technicalEnglish: Subject = {
  id: '215',
  name: 'Technical English',
  description: 'English for computing: reading, listening, speaking and writing on technical topics.',
  projects: [
    {
      title: 'Weekly assignments, exercises and active participation in class',
      summary: 'No content recorded.',
    },
    {
      title: 'Weekly exams: reading, listening, speaking, writing or use of English',
      summary: 'No content recorded.',
    },
  ],
};

/** Second semester */

const advancedAlgorithmsAndDataStructure: Subject = {
  id: '221',
  name: 'Advanced Algorithms and Data Structure',
  description: 'Searching, quadratic and logarithmic sorting, trees and graphs.',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
    {
      title: 'Coursework in C++: big number arithmetic. Abstraction mechanisms: classes, operator overloading, derived classes, templates, exception handling and class hierarchies',
      summary: 'Unsigned, integer and rational numbers of any size, for bases 2, 8, 10 and 16 as class templates, ending in a calculator that evaluates expressions in reverse Polish notation.',
      tools: ['C++', 'Make'],
      parts: 3,
      directories: [
        { path: 'assets/projects/advanced-algorithms-and-data-structure/labs/24-25-ayeda-p01-big-numbers' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/labs/24-25-ayeda-p02-positional-notation' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/labs/24-25-ayeda-p03-number-calculator' },
      ],
    },
    {
      title: 'Coursework in C++: hashing, sorting and trees',
      summary: 'Hash table with open and closed hashing and several dispersion and exploration functions, a set of quadratic and logarithmic sorting algorithms, and binary search trees and AVL trees with rotations.',
      tools: ['C++', 'Make'],
      parts: 3,
      directories: [
        { path: 'assets/projects/advanced-algorithms-and-data-structure/labs/24-25-ayeda-p04-hash-search' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/labs/24-25-ayeda-p05-sorting' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/labs/24-25-ayeda-p06-trees' },
      ],
    },
  ],
};

const networksAndDistributedSystems: Subject = {
  id: '222',
  name: 'Networks and Distributed Systems',
  description: 'The layers of the TCP/IP model: physical, link, network, transport and application.',
  projects: [
    {
      title: 'Lab in pairs: protocol analysis with Wireshark',
      summary: 'Traffic captures to study the Ethernet and ARP link-layer protocols and the IP and ICMP network-layer protocols.',
      tools: ['Wireshark'],
      files: [{ path: 'assets/projects/networks-and-distributed-systems/labs/25-26-rsd-protocol-analysis/protocol-analysis-wireshark-report.pdf' }],
      directories: [{ path: 'assets/projects/networks-and-distributed-systems/labs/25-26-rsd-protocol-analysis' }],
    },
    {
      title: 'Lab in pairs: network devices with GNS3',
      summary: 'Simulated networks with switches and VLANs, static routing and dynamic routing with RIP on FRR routers.',
      tools: ['GNS3', 'FRRouting', 'Wireshark'],
      files: [{ path: 'assets/projects/networks-and-distributed-systems/labs/25-26-rsd-network-devices/network-devices-gns3-report.pdf' }],
      directories: [{ path: 'assets/projects/networks-and-distributed-systems/labs/25-26-rsd-network-devices' }],
    },
    {
      title: 'Project in pairs: Gopher and Gemini servers with sockets in C++',
      summary: 'TCP socket servers for the Gopher (RFC 1436) and Gemini protocols: directory menus, text and binary files, MIME types, path traversal protection and TLS for Gemini with OpenSSL.',
      tools: ['C++', 'Make', 'TCP sockets', 'OpenSSL'],
      directories: [{ path: 'assets/projects/networks-and-distributed-systems/project/25-26-rsd-sockets-protocol-server' }],
    },
  ],
};

const systemsAdministration: Subject = {
  id: '223',
  name: 'Systems Administration',
  description: 'User and resource management in Linux and in Windows.',
  projects: [
    {
      title: 'Lab in pairs: identity management in Linux and NFS',
      summary: 'Users and passwords, DNS, Kerberos, LDAP and the Dogtag certificate system, and access to shared resources over NFS.',
      tools: ['Linux', 'Kerberos', 'LDAP', 'Dogtag', 'NFS'],
      files: [{ path: 'assets/projects/systems-administration/labs/linux-identity-management-nfs-report.pdf' }],
    },
    {
      title: 'Labs: users and protection in Windows Server',
      summary: 'Domains, users and shared folders, a file server, and group policies with delegation of control.',
      tools: ['Windows Server', 'PowerShell'],
      files: [{ path: 'assets/projects/systems-administration/labs/windows-users-and-protection-report.pdf' }],
    },
    {
      title: 'Video script in pairs: a web server in Windows Server',
      summary: 'The script of a video on deploying an IIS web server with HTTPS and its own certificate authority.',
      tools: ['Windows Server', 'IIS'],
      files: [{ path: 'assets/projects/systems-administration/labs/windows-web-server-video-script.pdf' }],
    },
  ],
};

const fundamentalsOfSoftwareEngineering: Subject = {
  id: '224',
  name: 'Fundamentals of Software Engineering',
  description: 'Product and process. Tools, techniques and practices. Development methodology.',
  projects: [
    {
      title: 'Weekly practices with UML diagramming tools: Lucidchart, Visual Paradigm, draw.io',
      summary: 'No content recorded.',
      tools: ['UML', 'Lucidchart', 'Visual Paradigm', 'draw.io'],
    },
    {
      title: 'Project in a group of 6: agile development of a collaborative platform',
      summary: 'User stories with acceptance criteria and a C++ console application for project management: sign-up and login with SHA-256 password hashes, projects, documents, messages, reminders and notification preferences.',
      tools: ['C++', 'CMake', 'CppUnit', 'nlohmann/json', 'OpenSSL', 'Kanban'],
      files: [{ path: 'assets/projects/fundamentals-of-software-engineering/project/25-26-fis-p07-collaborative-platform/docs/agile-development-report.pdf' }],
      directories: [{ path: 'assets/projects/fundamentals-of-software-engineering/project/25-26-fis-p07-collaborative-platform' }],
    },
  ],
};

const codeOfEthicsAndLegalAspects: Subject = {
  id: '225',
  name: 'Code of Ethics and Legal Aspects',
  description: 'Protection of personal data. Professional ethics. Contracting.',
  projects: [
    {
      title: 'Weekly assignments in a group of 3',
      summary: 'A selection of the weekly assignments.',
      files: [
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/assignments/p01-synthetic-data-and-data-protection-report.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/assignments/p02-data-ethics-in-the-metaverse-report.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/assignments/p03-initial-analysis-and-technical-specifications-report.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/assignments/p04-contracts-report.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/assignments/p04-contracting-concept-map.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/assignments/p05-public-tenders-report.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/assignments/p06-human-resources-quiz.pdf' },
      ],
    },
  ],
};

/** Third year */
/** First semester */

const databases: Subject = {
  id: '311',
  name: 'Databases',
  description: 'Principles of database management systems, the data dictionary, the concept of a data model, and data models. Relational model. SQL: DML, DDL and DCL.',
  projects: [
    {
      title: 'Lab reports with Oracle: SQL queries, transactions and data definition',
      summary: 'The interactive query processor, analysis of a teaching management database, creating and loading a database, basic, multiple-table and advanced queries, transaction control and data definition.',
      tools: ['Oracle Database', 'SQL', 'SQL*Plus'],
      parts: 8,
      files: [
        { path: 'assets/projects/databases/labs/25-26-bd-p01-interactive-query-processor-basics/p01-report.pdf' },
        { path: 'assets/projects/databases/labs/25-26-bd-p02-teaching-management-database-analysis/p02-report.pdf' },
        { path: 'assets/projects/databases/labs/25-26-bd-p03-database-creation-and-loading/p03-report.pdf' },
        { path: 'assets/projects/databases/labs/25-26-bd-p04-basic-queries/p04-report.pdf' },
        { path: 'assets/projects/databases/labs/25-26-bd-p05-multiple-table-queries/p05-report.pdf' },
        { path: 'assets/projects/databases/labs/25-26-bd-p06-advanced-queries/p06-report.pdf' },
        { path: 'assets/projects/databases/labs/25-26-bd-p07-transaction-control/p07-report.pdf' },
        { path: 'assets/projects/databases/labs/25-26-bd-p08-data-definition/p08-report.pdf' },
      ],
      directories: [{ path: 'assets/projects/databases/labs' }],
    },
  ],
};

const artificialIntelligence: Subject = {
  id: '312',
  name: 'Artificial Intelligence',
  description: 'Foundations. Uninformed, informed (heuristic) and adversarial search. Knowledge-based formalization, representation and reasoning. Introduction to machine learning.',
  projects: [
    {
      title: 'Coursework in C++: uninformed and informed search',
      summary: 'Breadth-first and depth-first search on weighted graphs, and A* with Manhattan and Euclidean heuristics to cross a maze, also when the maze changes while the agent moves through it.',
      tools: ['C++', 'Make'],
      parts: 2,
      files: [{ path: 'assets/projects/artificial-intelligence/labs/25-26-ia-p02-informed-search/p02-report.pdf' }],
      directories: [
        { path: 'assets/projects/artificial-intelligence/labs/25-26-ia-p01-uninformed-search' },
        { path: 'assets/projects/artificial-intelligence/labs/25-26-ia-p02-informed-search' },
      ],
    },
    {
      title: 'Coursework in Prolog: rule simulation',
      summary: 'Programs in Prolog that simulate rules. No content recorded.',
      tools: ['Prolog'],
    },
    {
      title: 'Lab: classification and k-means clustering',
      summary: 'Iris classified with k-nearest neighbors and decision trees, and clustered with k-means, in two notebooks, and a k-means implementation written from scratch and compared with the scikit-learn one, with a study of its sensitivity to initialization and to local minima.',
      tools: ['Python', 'scikit-learn', 'pandas', 'NumPy', 'Matplotlib', 'Jupyter'],
      files: [{ path: 'assets/projects/artificial-intelligence/labs/25-26-ia-p04-1-k-means-clustering/docs/p04-1-report.pdf' }],
      directories: [{ path: 'assets/projects/artificial-intelligence/labs/25-26-ia-p04-1-k-means-clustering' }],
    },
    {
      title: 'Notebook: pretrained neural networks',
      summary: 'Pretrained Hugging Face models for sentiment analysis, translation, object detection, handwriting recognition and image captioning.',
      tools: ['Python', 'Jupyter', 'Hugging Face Transformers'],
      files: [{ path: 'assets/projects/artificial-intelligence/labs/p04-2-pretrained-neural-networks.ipynb' }],
    },
    {
      title: 'Presentation: OpenAI Microscope and Sora',
      summary: 'Purpose, learning model and an example of use of two OpenAI tools: Microscope, which visualizes the neurons of vision models, and Sora, which generates video.',
      tools: ['OpenAI Microscope', 'Sora'],
      files: [{ path: 'assets/projects/artificial-intelligence/presentations/p04-3-openai-microscope-and-sora-presentation.pdf' }],
    },
  ],
};

const humanComputerInteractionSystems: Subject = {
  id: '313',
  name: 'Human-Computer Interaction Systems',
  description: 'Human factors. User-centered design. UX methodologies. Interaction systems and design, and design of interactive interfaces.',
  projects: [
    {
      title: 'Project in a group of 4: UX design of an accessible tourist guide for Tenerife',
      summary: 'Kickoff and UX research with benchmarking, interviews and an empathy map, discovery with a Lean UX canvas and an opportunity map, definition with user journeys and flows, prototyping, and a final video and presentation.',
      tools: ['Lean UX', 'User research', 'User journeys'],
      files: [
        { path: 'assets/projects/human-computer-interaction-systems/project/25-26-sipc-ux-project-accessible-tenerife-guide/05-final-delivery/final-delivery.pdf' },
        { path: 'assets/projects/human-computer-interaction-systems/project/25-26-sipc-ux-project-accessible-tenerife-guide/04-video/final-presentation.pdf' },
        { path: 'assets/projects/human-computer-interaction-systems/project/25-26-sipc-ux-project-accessible-tenerife-guide/04-video/accessible-tenerife-guide-video.mp4' },
      ],
      directories: [{ path: 'assets/projects/human-computer-interaction-systems/project/25-26-sipc-ux-project-accessible-tenerife-guide' }],
    },
    {
      title: 'Lab 1 in a group of 3: tangible interface prototyping',
      summary: 'Accessible prototype in Figma with a home screen, a form and more connected screens, presented in an explanatory video.',
      tools: ['Figma'],
      files: [
        { path: 'assets/projects/human-computer-interaction-systems/labs/25-26-sipc-p01-tangible-interface-prototyping/p01-report.pdf' },
        { path: 'assets/projects/human-computer-interaction-systems/labs/25-26-sipc-p01-tangible-interface-prototyping/tangible-interface-prototype-video.mp4' },
      ],
      directories: [{ path: 'assets/projects/human-computer-interaction-systems/labs/25-26-sipc-p01-tangible-interface-prototyping' }],
    },
    {
      title: 'Lab 2 in a group of 3: intangible interface prototyping (voice)',
      summary: 'Analysis of a voice assistant skill from the point of view of cognitive, visual, hearing, motor and emotional diversity, with an improved interaction flow.',
      tools: ['Amazon Alexa'],
      files: [{ path: 'assets/projects/human-computer-interaction-systems/labs/p02-voice-interface-prototyping-report.pdf' }],
    },
    {
      title: 'Lab 3 in a group of 3: gestural interaction devices',
      summary: 'Video that explains the code of the lab, built with MediaPipe hand tracking, Pygame and Pymunk.',
      tools: ['Python', 'MediaPipe', 'Pygame', 'Pymunk'],
      files: [{ path: 'assets/projects/human-computer-interaction-systems/labs/25-26-sipc-p03-gestural-interaction-devices/hand-tracking-code-walkthrough-video.mp4' }],
      directories: [{ path: 'assets/projects/human-computer-interaction-systems/labs/25-26-sipc-p03-gestural-interaction-devices' }],
    },
    {
      title: 'Report in a group of 3: web accessibility',
      summary: 'A web accessibility report on ull.es.',
      tools: ['WAVE', 'Lighthouse'],
      files: [{ path: 'assets/projects/human-computer-interaction-systems/assignments/web-accessibility-ull-es-report.pdf' }],
    },
    {
      title: 'FuturUX: analysis of the film Elysium',
      summary: 'Users, needs and technologies of the film Elysium (2013), and how the design of its interfaces reflects inequality.',
      files: [{ path: 'assets/projects/human-computer-interaction-systems/assignments/futurux-elysium-film-analysis-report.pdf' }],
    },
  ],
};

const programmingLanguagesAndParadigms: Subject = {
  id: '314',
  name: 'Programming Languages and Paradigms',
  description: 'Programming paradigms: imperative, concurrent and parallel, object-oriented, logic and functional programming.',
  projects: [
    {
      title: 'Coursework in Ruby, C++, Haskell and Prolog: tools, paradigms and methodologies',
      summary: 'Git branch reorganization and the Ruby toolchain, one statistics program written in imperative, functional and logic languages, unit testing and test-driven development, and a documented Ruby gem.',
      tools: ['Ruby', 'C++', 'Haskell', 'Prolog', 'Git', 'Rake', 'Guard', 'YARD', 'RubyGems'],
      partialTools: { 'Ruby': 5, 'C++': 1, 'Haskell': 1, 'Prolog': 1, 'Git': 3, 'Rake': 4, 'Guard': 2, 'YARD': 2, 'RubyGems': 2 },
      parts: 6,
      directories: [
        { path: 'assets/projects/programming-languages-and-paradigms/labs/25-26-lpp-p03-git-branch-reorganization' },
        { path: 'assets/projects/programming-languages-and-paradigms/labs/25-26-lpp-p04-programming-paradigms' },
        { path: 'assets/projects/programming-languages-and-paradigms/labs/25-26-lpp-p05-p06-methodologies' },
        { path: 'assets/projects/programming-languages-and-paradigms/labs/25-26-lpp-p07-p08-libraries' },
      ],
    },
    {
      title: 'Coursework in Ruby: a domain-specific language for surgical services',
      summary: 'A Ruby gem in four versions: inheritance, polymorphism and comparison, functional programming with blocks and closures, and a metaprogrammed DSL that builds surgical services with their operating rooms, equipment and staff. Tested with RSpec.',
      tools: ['Ruby', 'RSpec', 'Rake', 'Guard', 'YARD', 'Bundler'],
      parts: 4,
      directories: [{ path: 'assets/projects/programming-languages-and-paradigms/labs/25-26-lpp-p09-p12-dsl' }],
    },
  ],
};

const informaticProjectManagement: Subject = {
  id: '315',
  name: 'Informatic Project Management',
  description: 'Project life cycle, organization and management. Scope, time and cost management.',
  projects: [
    {
      title: 'Project in a group of 5: PRADON, smart sensing for university spaces',
      summary: 'Research on sensors and costs, project charter, project management plan and ProjectLibre schedule for a sensor network that monitors air quality, radon and energy use in the spaces of the Universidad de La Laguna.',
      tools: ['ProjectLibre'],
      files: [
        { path: 'assets/projects/informatic-project-management/project/25-26-gpi-pradon-smart-sensing/ull-project-research-report.pdf' },
        { path: 'assets/projects/informatic-project-management/project/25-26-gpi-pradon-smart-sensing/project-charter.pdf' },
        { path: 'assets/projects/informatic-project-management/project/25-26-gpi-pradon-smart-sensing/project-management-plan.pdf' },
        { path: 'assets/projects/informatic-project-management/project/25-26-gpi-pradon-smart-sensing/project-schedule.pod' },
      ],
      directories: [{ path: 'assets/projects/informatic-project-management/project/25-26-gpi-pradon-smart-sensing' }],
    },
  ],
};

/** Second semester */

const languageProcessors: Subject = {
  id: '321',
  name: 'Language Processors',
  description: 'Language definition and design. Lexical, syntax and semantic analysis. Code generation and optimization.',
  projects: [
    {
      title: 'Lab reports: language processors, development methodology and environment',
      summary: 'Reports in GitHub Flavored Markdown on languages, compilers, interpreters and transpilers, a GitHub Codespace with a Dockerfile to run Flex and Bison, and a Jison project on a virtual machine.',
      tools: ['Markdown', 'GitHub Codespaces', 'Docker', 'Flex', 'Bison', 'Jison', 'Node.js'],
      partialTools: { 'GitHub Codespaces': 1, 'Docker': 1, 'Flex': 1, 'Bison': 1, 'Jison': 1, 'Node.js': 1 },
      parts: 3,
      directories: [
        { path: 'assets/projects/language-processors/labs/25-26-pl-p01-report-writing' },
        { path: 'assets/projects/language-processors/labs/25-26-pl-p02-development-methodology' },
        { path: 'assets/projects/language-processors/labs/25-26-pl-p03-development-environment' },
      ],
    },
    {
      title: 'Coursework in JavaScript: syntax-directed translation with Jison',
      summary: 'An expression calculator defined in Jison: single-line and multi-line comments, decimal and scientific numbers, parentheses, and operator associativity and precedence worked out with derivation trees. Tested with Jest.',
      tools: ['JavaScript', 'Jison', 'Jest', 'Node.js'],
      parts: 2,
      directories: [
        { path: 'assets/projects/language-processors/labs/25-26-pl-p04-syntax-directed-translation' },
        { path: 'assets/projects/language-processors/labs/25-26-pl-p05-associativity-and-precedence' },
      ],
    },
    {
      title: 'Coursework in JavaScript: a Dragon to JavaScript transpiler',
      summary: 'A lexer and an LALR(1) parser in Jison for the Drago language of the Dragon Book, which build Babel-compatible ASTs and generate JavaScript with source maps, with control flow, arrays, console output and error location.',
      tools: ['JavaScript', 'Jison', 'Babel', 'Jest', 'Node.js', 'GitHub Pages'],
      parts: 3,
      directories: [{ path: 'assets/projects/language-processors/labs/25-26-pl-p06-p08-dragon-to-javascript' }],
    },
    {
      title: 'Coursework in JavaScript: a Dragon compiler to JavaScript and LLVM IR',
      summary: 'The Drago compiler extended with code generation, error handling, scope analysis, a type system and LLVM IR output, tested with Jest and GitHub Actions.',
      tools: ['JavaScript', 'Jison', 'Babel', 'LLVM IR', 'Jest', 'GitHub Actions', 'GitHub Pages'],
      parts: 4,
      directories: [{ path: 'assets/projects/language-processors/labs/25-26-pl-p09-p12-dragon-compiler' }],
    },
  ],
};

const algorithmDesignAndAnalysis: Subject = {
  id: '322',
  name: 'Algorithm Design and Analysis',
  description: 'Computational complexity and algorithmics. Divide and conquer. Dynamic programming. Approximate algorithms: metaheuristics. Branch and bound. Backtracking.',
  projects: [
    {
      title: 'Coursework in pairs in C++: algorithm analysis and a RAM machine simulator',
      summary: 'Matrix multiplication with interchangeable strategies and time measurements, and a Random Access Machine simulator built with the Strategy pattern that counts the instructions a program executes.',
      tools: ['C++', 'CMake'],
      parts: 2,
      files: [{ path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p01-algorithm-analysis/docs/p01-report.pdf' }],
      directories: [
        { path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p01-algorithm-analysis' },
        { path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p02-ram-machine-simulator' },
      ],
    },
    {
      title: 'Coursework in pairs in C++: divide and conquer and dynamic programming',
      summary: 'MergeSort and QuickSort on a Template Method framework, and employee shift scheduling solved by divide and conquer, dynamic programming and a greedy algorithm, with heatmaps of the schedules.',
      tools: ['C++', 'CMake', 'nlohmann/json', 'Python', 'NumPy', 'Matplotlib'],
      partialTools: { 'Python': 1, 'NumPy': 1, 'Matplotlib': 1 },
      parts: 2,
      files: [{ path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p03-divide-and-conquer/docs/p03-report.pdf' }],
      directories: [
        { path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p03-divide-and-conquer' },
        { path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p04-dynamic-programming' },
      ],
    },
    {
      title: 'Coursework in C++: metaheuristics for facility location',
      summary: 'The multi-source capacitated facility location problem with customer incompatibilities, solved with greedy, GRASP and GVNS algorithms and local searches such as VND and RVND.',
      tools: ['C++', 'CMake'],
      files: [{ path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p05-ms-cflp-ci-metaheuristics/docs/p05-report.pdf' }],
      directories: [{ path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p05-ms-cflp-ci-metaheuristics' }],
    },
    {
      title: 'Coursework in C++: branch and bound for the maximum diversity problem',
      summary: 'The maximum diversity problem solved by brute force, a greedy algorithm and branch and bound with upper bounds.',
      tools: ['C++', 'CMake'],
      files: [{ path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p06-maximum-diversity-branch-and-bound/docs/p06-report.md' }],
      directories: [{ path: 'assets/projects/algorithm-design-and-analysis/labs/25-26-daa-p06-maximum-diversity-branch-and-bound' }],
    },
  ],
};

const interactiveApplicationProgramming: Subject = {
  id: '323',
  name: 'Interactive Application Programming',
  description: 'Introduction to JavaScript, TypeScript, HTML and CSS. Basic 2D and 3D programming techniques, and data visualization. User interface design and programming. Event-driven programming and interactive web applications.',
  projects: [
    {
      title: 'Presentation in a group of 3: static code analysis with SonarQube',
      summary: 'Static code analysis and SonarQube, with a guide to install it locally.',
      tools: ['SonarQube', 'Docker'],
      files: [
        { path: 'assets/projects/interactive-application-programming/presentations/sonarqube-static-code-analysis-slides.pdf' },
        { path: 'assets/projects/interactive-application-programming/presentations/sonarqube-local-installation-slides.pdf' },
      ],
    },
  ],
};

const advancedArtificialIntelligence: Subject = {
  id: '324',
  name: 'Advanced Artificial Intelligence',
  description: 'Advanced knowledge-based systems: Bayesian, decision and dynamic Bayesian networks. Natural language processing: language models, word embeddings and text classification. Planning.',
  projects: [
    {
      title: 'Labs in pairs and in a group of 3: exercises from the problem sheets',
      summary: 'Labs 1 to 5 solve exercises of the problem sheets: conditional inference over a joint distribution of binary variables in C++, and Bayesian networks, decision networks under uncertainty, learning and dynamic Bayesian networks modeled in GeNIe.',
      tools: ['C++', 'Make', 'GeNIe'],
      partialTools: { 'C++': 1, 'Make': 1, 'GeNIe': 4 },
      parts: 5,
      files: [
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p01-conditional-inference/docs/p01-report.pdf' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p02-bayesian-networks/docs/p02-report.pdf' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p03-decision-under-uncertainty/docs/p03-report.pdf' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p04-decision-networks-and-learning/docs/p04-report.pdf' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p05-dynamic-bayesian-networks/docs/p05-report.pdf' },
      ],
      directories: [
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p01-conditional-inference' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p02-bayesian-networks' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p03-decision-under-uncertainty' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p04-decision-networks-and-learning' },
        { path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p05-dynamic-bayesian-networks' },
      ],
    },
    {
      title: 'Lab: Markov language models',
      summary: 'N-gram language models with Laplace smoothing on a corpus of song lyrics: text generation, log-likelihood, perplexity and word clouds.',
      tools: ['Python', 'NLTK', 'WordCloud', 'pandas', 'Matplotlib', 'seaborn', 'Google Colab'],
      files: [{ path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p06-markov-language-models/docs/p06-report.pdf' }],
      directories: [{ path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p06-markov-language-models' }],
    },
    {
      title: 'Lab: word embeddings with Word2Vec',
      summary: 'Word2Vec embeddings trained on song lyrics: search for similar words, PCA and t-SNE plots, and an export to the TensorFlow Embedding Projector.',
      tools: ['Python', 'gensim', 'PyTorch', 'NLTK', 'scikit-learn', 'Matplotlib', 'TensorFlow Embedding Projector', 'Google Colab'],
      files: [{ path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p07-word-embeddings/docs/embedding-projector-screenshot.png' }],
      directories: [{ path: 'assets/projects/advanced-artificial-intelligence/labs/25-26-iaa-p07-word-embeddings' }],
    },
    {
      title: 'Lab report in pairs: classification with PAD and RNN networks',
      summary: 'Song lyrics classified by the gender of their authors with PAD and recurrent neural networks, and how the size of the corpus, the context or sequence length and the number of epochs change the results.',
      tools: ['Python', 'PyTorch', 'Google Colab'],
      files: [{ path: 'assets/projects/advanced-artificial-intelligence/labs/p08-pad-and-rnn-classification-report.pdf' }],
    },
    {
      title: 'Lab: planning with PDDL',
      summary: 'A Tower of Hanoi problem with five disks written in PDDL.',
      tools: ['PDDL'],
      files: [{ path: 'assets/projects/advanced-artificial-intelligence/labs/p10-hanoi-problem.pddl' }],
    },
    {
      title: 'Project: classification of poetry and rap texts',
      summary: 'Classifiers that label texts as poetry or rap, built with PAD networks, recurrent networks and transformers: preprocessing and tokenization, vocabulary, training and evaluation, and a notebook that classifies a new corpus.',
      tools: ['Python', 'PyTorch', 'spaCy', 'Google Colab'],
      files: [{ path: 'assets/projects/advanced-artificial-intelligence/project/25-26-iaa-nlp-poetry-or-rap-classification/data/classification-results.csv' }],
      directories: [{ path: 'assets/projects/advanced-artificial-intelligence/project/25-26-iaa-nlp-poetry-or-rap-classification' }],
    },
  ],
};

const intelligentDataProcessing: Subject = {
  id: '325',
  name: 'Intelligent Data Processing',
  description: 'Data preprocessing. Supervised and unsupervised learning. Neural networks: perceptron, multilayer perceptron and self-organizing maps. Quantum machine learning.',
  projects: [
    {
      title: 'Lab: web text clustering',
      summary: 'A corpus of web pages downloaded from a Google advanced search, turned into TF-IDF vectors with stemming and stop-word removal, and grouped with k-means.',
      tools: ['Bash', 'wget', 'Python', 'NLTK', 'Beautiful Soup', 'scikit-learn', 'Google Colab'],
      files: [{ path: 'assets/projects/intelligent-data-processing/labs/web-text-clustering-tf-idf-k-means.ipynb' }],
    },
    {
      title: 'Lab: classification trees in R',
      summary: 'Decision trees that predict home loan approval, tuned with 10-fold cross-validation and the ROC metric, and evaluated with confusion matrices and variable importance.',
      tools: ['R', 'caret', 'rpart', 'Google Colab'],
      files: [{ path: 'assets/projects/intelligent-data-processing/labs/classification-trees-home-loan-approval.ipynb' }],
    },
    {
      title: 'Lab: neural networks for handwritten digits',
      summary: 'A perceptron and a multilayer perceptron that recognize handwritten digits, with early stopping, a search for the learning rate and the number of hidden units, and ROC curves.',
      tools: ['Python', 'scikit-learn', 'NumPy', 'Matplotlib', 'Google Colab'],
      files: [{ path: 'assets/projects/intelligent-data-processing/labs/neural-networks-perceptron-and-mlp.ipynb' }],
    },
    {
      title: 'Lab: self-organizing map',
      summary: 'A counterpropagation network, a self-organizing map followed by a perceptron, for the same handwritten digits, built on the lecturer\'s example code.',
      tools: ['Python', 'NeuPy', 'scikit-learn', 'Google Colab'],
      files: [{ path: 'assets/projects/intelligent-data-processing/labs/self-organizing-map-counterpropagation.ipynb' }],
    },
    {
      title: 'Demo: competitive learning with DemoGNG',
      summary: 'Interactive simulator by Bernd Fritzke that shows how self-organizing maps, neural gas and growing neural gas adapt to a distribution of data.',
      tools: ['DemoGNG'],
      link: 'https://www.demogng.de/',
    },
    {
      title: 'Lab: quantum machine learning with Qiskit',
      summary: 'Quantum circuits with superposition and entanglement, simulated with Qiskit, and the first steps of a variational quantum classifier for the Iris dataset, compared with a classical SVC.',
      tools: ['Python', 'Qiskit', 'Qiskit Machine Learning', 'scikit-learn', 'pandas', 'Matplotlib', 'Google Colab'],
      files: [{ path: 'assets/projects/intelligent-data-processing/labs/quantum-machine-learning-qiskit.ipynb' }],
    },
  ],
};

/** Fourth year */
/** First semester */

const computerVision: Subject = {
  id: '411',
  name: 'Computer Vision',
  description: 'Image formation, light and color. Image processing: basic and geometric operations. Edge detection.',
  projects: [
    {
      title: 'Labs in pairs: image filters',
      summary: 'Labs 3 and 4 in MATLAB: gamma correction in the L*a*b* color space, denoising with Gaussian kernels, interpolation, separable and sliding filters, and edges with derivative and difference of Gaussians filters.',
      tools: ['MATLAB', 'Image Processing Toolbox'],
      parts: 2,
      files: [{ path: 'assets/projects/computer-vision/labs/p03-p04-image-filters-report.pdf' }],
    },
    {
      title: 'Labs in pairs: image transforms',
      summary: 'Labs 5 to 7 in MATLAB: the discrete cosine transform and compression by energy, image rotation with interpolation, a recursive Haar wavelet, the Fourier transform with disk filters, and Laplacian pyramids that blend two images.',
      tools: ['MATLAB', 'Image Processing Toolbox'],
      parts: 3,
      files: [{ path: 'assets/projects/computer-vision/labs/p05-p06-p07-transforms-report.pdf' }],
      directories: [
        { path: 'assets/projects/computer-vision/labs/26-27-vpc-p05-discrete-cosine-transform' },
        { path: 'assets/projects/computer-vision/labs/26-27-vpc-p06-rotation-and-haar-wavelet' },
        { path: 'assets/projects/computer-vision/labs/26-27-vpc-p07-fourier-and-image-pyramids' },
      ],
    },
    {
      title: 'Lab: pending',
      summary: 'One more lab of the subject. No content recorded.',
    },
  ],
};

const computationalRobotics: Subject = {
  id: '412',
  name: 'Computational Robotics',
  description: 'Manipulation robotics and mobile robotics. Handling uncertainty, sensors, actuators and SLAM techniques.',
  projects: [
    {
      title: 'Labs: forward and inverse kinematics',
      summary: 'Labs 1 and 2: the pose of several manipulators computed with Denavit–Hartenberg parameters, and the cyclic coordinate descent (CCD) algorithm for arms with revolute and prismatic joints with limits.',
      tools: ['Python', 'NumPy', 'Matplotlib', 'Google Colab'],
      parts: 2,
      files: [
        { path: 'assets/projects/computational-robotics/labs/p01-p02-forward-and-inverse-kinematics.ipynb' },
        { path: 'assets/projects/computational-robotics/labs/p01-p04-kinematics-localization-and-particle-filter-report.pdf' },
      ],
    },
    {
      title: 'Labs: localization and particle filter',
      summary: 'Labs 3 and 4: a mobile robot with noise that locates itself from its distances to beacons, first with a coarse and a fine grid search and then with a particle filter, and how the parameters change the result.',
      tools: ['Python', 'NumPy', 'Matplotlib', 'Google Colab'],
      parts: 2,
      files: [
        { path: 'assets/projects/computational-robotics/labs/p03-p04-localization-and-particle-filter.ipynb' },
        { path: 'assets/projects/computational-robotics/labs/p01-p04-kinematics-localization-and-particle-filter-report.pdf' },
      ],
    },
    {
      title: 'Project: particle filter for a quadcopter',
      summary: 'Final project in progress: a video that explains the particle filter applied to a quadcopter. No content recorded.',
    },
  ],
};

const intelligentInterfaces: Subject = {
  id: '413',
  name: 'Intelligent Interfaces',
  description: 'Natural and multimodal interfaces. Virtual reality and augmented reality.',
  projects: [
    {
      title: 'Labs: Unity and C# scripts',
      summary: 'Labs 1 to 3: scripts with vectors, input and transforms, the physics engine with static, dynamic and kinematic bodies, and groups of objects coordinated by delegates and events.',
      tools: ['Unity', 'C#'],
      parts: 3,
      directories: [
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p01-introduction-to-csharp-scripts' },
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p02-movement-and-physics' },
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p03-delegates-and-events' },
      ],
    },
    {
      title: 'Labs: virtual reality',
      summary: 'Labs 4 and 5: an Android scene with the Google Cardboard XR Plugin, where the player collects objects by looking at them, and a scene with locomotion and objects to grab with the XR Interaction Toolkit.',
      tools: ['Unity', 'C#', 'Google Cardboard XR Plugin', 'XR Interaction Toolkit', 'OpenXR', 'Android'],
      parts: 2,
      directories: [
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p04-google-cardboard' },
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p05-xr-interaction-toolkit' },
      ],
    },
    {
      title: 'Labs: augmented reality',
      summary: 'Labs 6 and 7: 3D models over two image targets with Vuforia, and an Android car game that starts from the Google AR Foundation codelab and adds a score.',
      tools: ['Unity', 'C#', 'Vuforia Engine', 'AR Foundation', 'Google ARCore XR Plugin', 'Android'],
      parts: 2,
      directories: [
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p06-vuforia-augmented-reality' },
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p07-ar-foundation' },
      ],
    },
    {
      title: 'Labs: microphone, camera and sensors',
      summary: 'Labs 8 and 9: sound recorded with the microphone and the webcam shown inside the scene, and an Android application that reads the sensors of the phone and moves a character with them.',
      tools: ['Unity', 'C#', 'Unity Input System', 'Android'],
      parts: 2,
      files: [
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p08-microphone-and-camera/docs/shield-sound-demo.mp4' },
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p09-sensors/docs/figures/video-1.gif' },
      ],
      directories: [
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p08-microphone-and-camera' },
        { path: 'assets/projects/intelligent-interfaces/labs/26-27-ii-p09-sensors' },
      ],
    },
    {
      title: 'Seminars in a group of 3',
      summary: 'Five seminars: the future of intelligent interfaces, a comparison of virtual reality devices, the review of an article on virtual reality interfaces, augmented reality applications, and transformations, cameras and matrices in Unity.',
      tools: ['Unity', 'C#'],
      partialTools: { 'Unity': 1, 'C#': 1 },
      parts: 5,
      files: [
        { path: 'assets/projects/intelligent-interfaces/seminars/seminar-01-future-of-intelligent-interfaces-report.pdf' },
        { path: 'assets/projects/intelligent-interfaces/seminars/seminar-02-virtual-reality-devices-report.pdf' },
        { path: 'assets/projects/intelligent-interfaces/seminars/seminar-03-virtual-reality-interface-article-review.pdf' },
        { path: 'assets/projects/intelligent-interfaces/seminars/seminar-04-augmented-reality-applications-report.pdf' },
      ],
      directories: [{ path: 'assets/projects/intelligent-interfaces/seminars/seminar-05-virtual-worlds' }],
    },
    {
      title: 'Presentation in a group of 3: emotional communication and affective computing',
      summary: 'Emotional communication and affective computing.',
      files: [{ path: 'assets/projects/intelligent-interfaces/presentations/emotional-communication-and-affective-computing-slides.pdf' }],
    },
    {
      title: 'Project: final project',
      summary: 'Final project in progress, which applies what was learned in the subject. No content recorded.',
    },
  ],
};

const intelligentSystems: Subject = {
  id: '414',
  name: 'Intelligent Systems',
  description: 'Agent-based systems. Coding agents. Decision making. Perception systems and effector systems.',
  projects: [
    {
      title: 'Lab: an image classifier built with the coding agent Kilo Code',
      summary: 'A desktop application that recognizes garments with a random forest trained on Fashion-MNIST, made with Kilo Code: preprocessing of any image, comparison of four models, training and a graphical interface.',
      tools: ['Kilo Code', 'Python', 'scikit-learn', 'OpenCV', 'pandas', 'Matplotlib', 'Pillow', 'Tkinter', 'Jupyter'],
      directories: [{ path: 'assets/projects/intelligent-systems/labs/26-27-si-fashion-mnist-classifier' }],
    },
    {
      title: 'Presentations in a group of 3: coding agents and agent architecture',
      summary: 'Two presentations: what coding agents are and the tools that offer them, and the architecture of agents based on large language models.',
      tools: ['Cursor', 'GitHub Copilot', 'Claude Code'],
      partialTools: { 'Cursor': 1, 'GitHub Copilot': 1, 'Claude Code': 1 },
      parts: 2,
      files: [
        { path: 'assets/projects/intelligent-systems/presentations/coding-agents-slides.pdf' },
        { path: 'assets/projects/intelligent-systems/presentations/llm-based-agent-architecture-slides.pdf' },
      ],
    },
    {
      title: 'Weekly labs on theory',
      summary: 'Rule-based agents, architecture and components of multi-agent systems, and automated planning. No content recorded.',
    },
    {
      title: 'Project: an intelligent system',
      summary: 'Course project in progress, developed in every second weekly lab. No content recorded.',
    },
  ],
};

const computationalComplexity: Subject = {
  id: '415',
  name: 'Computational Complexity',
  description: 'Models of computation: Turing machines and primitive recursive functions. Decidability and reducibility. Complexity: P, NP and NP-complete.',
  projects: [
    {
      title: 'Labs in C++: models of computation',
      summary: 'Labs 1 to 3: a simulator of nondeterministic pushdown automata that accept by empty stack, a simulator of multitape Turing machines with two machines designed for it, and the power function built only with primitive recursive functions.',
      tools: ['C++', 'CMake', 'CTest', 'JFLAP'],
      partialTools: { 'JFLAP': 1 },
      parts: 3,
      directories: [
        { path: 'assets/projects/computational-complexity/labs/26-27-cc-p01-pushdown-automaton' },
        { path: 'assets/projects/computational-complexity/labs/26-27-cc-p02-turing-machine' },
        { path: 'assets/projects/computational-complexity/labs/26-27-cc-p03-primitive-recursive-functions' },
      ],
    },
    {
      title: 'Lab in a group of 4: polynomial reduction from SAT to 3-SAT',
      summary: 'Lab 4: a command-line tool that turns a SAT instance into a 3-SAT one in polynomial time. The full version also checks that both are equivalent with a SAT solver and draws them as graphs, and the light version keeps only the reduction. Both share the data, the report and the slides.',
      tools: ['Python', 'jsonschema', 'PySAT', 'NetworkX', 'Matplotlib'],
      files: [{ path: 'assets/projects/computational-complexity/labs/26-27-cc-p04-polynomial-reduction/docs/p04-report.pdf' }],
      directories: [{ path: 'assets/projects/computational-complexity/labs/26-27-cc-p04-polynomial-reduction' }],
    },
    {
      title: 'Report and presentation in a group of 4: formal verification of algorithms',
      summary: 'Why and how to prove that an algorithm is correct.',
      tools: ['Dafny', 'Rocq'],
      files: [
        { path: 'assets/projects/computational-complexity/presentations/formal-verification-of-algorithms-report.pdf' },
        { path: 'assets/projects/computational-complexity/presentations/formal-verification-of-algorithms-slides.pdf' },
      ],
    },
  ],
};

/** Second semester */

const emotionalIntelligence: Subject = {
  id: '421',
  name: 'Emotional Intelligence',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const externalInternships: Subject = {
  id: '422',
  name: 'External Internships',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const bachelorsThesis: Subject = {
  id: '423',
  name: "Bachelor's Thesis",
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

/**
 * Single source of truth for the academic path. Ids appear in the URL, so
 * changing one changes the deep links that point to it.
 */
export const ACADEMIC_YEARS: readonly AcademicYear[] = [
  {
    id: '1',
    label: '1st Year (2023–2024)',
    semesters: [
      {
        id: '1',
        name: 'First Semester',
        subjects: [fundamentalsOfComputerScience, algebra, calculus, physicalFoundationsOfEngineering, businessOrganization],
      },
      {
        id: '2',
        name: 'Second Semester',
        subjects: [algorithmsAndDataStructure, computerPrinciples, optimization, electronicAndDigitalSystems, engineeringGraphics],
      },
    ],
  },
  {
    id: '2',
    label: '2nd Year (2024–2025)',
    semesters: [
      {
        id: '1',
        name: 'First Semester',
        subjects: [statistics, computabilityAndAlgorithmics, computerStructure, operatingSystems, technicalEnglish],
      },
      {
        id: '2',
        name: 'Second Semester',
        subjects: [advancedAlgorithmsAndDataStructure, networksAndDistributedSystems, systemsAdministration, fundamentalsOfSoftwareEngineering, codeOfEthicsAndLegalAspects],
      },
    ],
  },
  {
    id: '3',
    label: '3rd Year (2025–2026)',
    semesters: [
      {
        id: '1',
        name: 'First Semester',
        subjects: [databases, artificialIntelligence, humanComputerInteractionSystems, programmingLanguagesAndParadigms, informaticProjectManagement],
      },
      {
        id: '2',
        name: 'Second Semester',
        subjects: [languageProcessors, algorithmDesignAndAnalysis, interactiveApplicationProgramming, advancedArtificialIntelligence, intelligentDataProcessing],
      },
    ],
  },
  {
    id: '4',
    label: '4th Year (2026–2027)',
    semesters: [
      {
        id: '1',
        name: 'First Semester',
        subjects: [computerVision, computationalRobotics, intelligentInterfaces, intelligentSystems, computationalComplexity],
      },
      {
        id: '2',
        name: 'Second Semester',
        subjects: [emotionalIntelligence, externalInternships, bachelorsThesis],
      },
    ],
  },
];
