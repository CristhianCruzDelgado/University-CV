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
      directories: [{ path: 'assets/projects/fundamentals-of-computer-science' }],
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
  description: 'Classical and modern physics. Signal theory: direct and alternating current, electric and magnetic fields, and semiconductors.',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
    {
      title: 'Laboratory sessions in pairs',
      summary: 'Laboratory work: digital multimeter and oscilloscope.',
    },
  ],
};

const businessOrganization: Subject = {
  id: '115',
  name: 'Business Organization',
  description: 'The firm and its environment. Finance, production and marketing.',
  projects: [
    {
      title: 'Group project',
      summary: 'Aula Empresarial: a business model built from scratch, applying the theory of the subject.',
      files: [{ path: 'assets/projects/business-organization/aula-empresarial.pdf' }],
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
      directories: [{ path: 'assets/projects/algorithms-and-data-structure' }],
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
      directories: [{ path: 'assets/projects/computer-principles' }],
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
      summary: 'No content recorded.',
    },
    {
      title: 'Coursework: digital representation of graphs, with C++',
      summary: 'Completion of C++ programs that solve graph problems: Kruskal and PDM.',
      directories: [{ path: 'assets/projects/optimization/graphs-cpp' }],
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
      files: [
        { path: 'assets/projects/electronic-and-digital-systems/report-logic-functions.pdf' },
        { path: 'assets/projects/electronic-and-digital-systems/report-random-counter.pdf' },
      ],
      directories: [{ path: 'assets/projects/electronic-and-digital-systems/simulations-vhdl' }],
    },
  ],
};

const engineeringGraphics: Subject = {
  id: '125',
  name: 'Engineering Graphics',
  description: 'Technical drawing, standardization, orthographic views, sections, dimensioning and descriptive geometry (dihedral and dimensioned projection), covering project drawings, assemblies, part drawings, technical diagrams and CAD.',
  projects: [
    {
      title: 'Coursework, with various applications: Autodesk, Blender, Polycam and Revit',
      summary: 'Introduction to 3D modelling, custom 3D design and graphics challenges.',
      files: [
        { path: 'assets/projects/engineering-graphics/report-point-clouds-3D-meshes.pdf' },
        { path: 'assets/projects/engineering-graphics/report-custom-3d-design.pdf' },
        { path: 'assets/projects/engineering-graphics/report-graphics-challenges.pdf' },
      ],
    },
    {
      title: 'Group project',
      summary: 'Virtual tour of an engineering project.',
      files: [{ path: 'assets/projects/engineering-graphics/report-engineering-project-virtual-tour.pdf' }],
    },
  ],
};

/** Second year */
/** First semester */

const statistics: Subject = {
  id: '211',
  name: 'Statistics',
  description: 'Descriptive statistics in one and two variables. Random variables: probability, multidimensional variables, and discrete and continuous probability distributions. Statistical inference.',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
    {
      title: 'Weekly practices in R',
      summary: 'No content recorded.',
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
      files: [{ path: 'assets/projects/computability-and-algorithmics/24-25-cya-p03-regular-expressions-CristhianCruzDelgado/p03-report.pdf' }],
      directories: [
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p05-finite-automata-CristhianCruzDelgado' },
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p07-grammars-CristhianCruzDelgado' },
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p09-turing-machines-CristhianCruzDelgado' },
      ],
    },
    {
      title: 'Coursework in C++: strings, regular expressions, automata and grammars',
      summary: 'Classes for alphabets, strings and languages, a C++ code analyser built on regular expressions, a finite automaton simulator and a grammar to Chomsky Normal Form converter.',
      directories: [
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p02-strings-CristhianCruzDelgado' },
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p04-regex-CristhianCruzDelgado' },
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p06-finite-automaton-CristhianCruzDelgado' },
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p08-grammar-CristhianCruzDelgado' },
      ],
    },
    {
      title: 'Coursework in C++: greedy and divide-and-conquer algorithms',
      summary: 'Euclidean minimum spanning tree of a set of points with a greedy algorithm, and convex hull with QuickHull by divide and conquer, both exported to Graphviz.',
      directories: [
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p11-greedy-CristhianCruzDelgado' },
        { path: 'assets/projects/computability-and-algorithmics/24-25-cya-p12-divide-and-conquer-CristhianCruzDelgado' },
      ],
    },
  ],
};

const computerStructure: Subject = {
  id: '213',
  name: 'Computer Structure',
  description: 'Internal structure of the computer and its functional units: memory and I/O, arithmetic logic unit and control unit.',
  projects: [
    {
      title: '4-bit ALU in Verilog',
      summary: 'Arithmetic logic unit with eight operations and zero, carry and sign flags, built from adders, logic cells and multiplexers, and checked by an automatic testbench.',
      directories: [{ path: 'assets/projects/computer-structure/ec-p01-alu-CristhianCruzDelgado' }],
    },
    {
      title: 'Single-cycle microcontroller in Verilog',
      summary: 'Datapath with register file, ALU, program counter and program memory, simulated with Icarus Verilog and GTKWave.',
      files: [{ path: 'assets/projects/computer-structure/ec-p02-cpu-CristhianCruzDelgado/microcontroller-simulation-gtkwave.png' }],
      directories: [{ path: 'assets/projects/computer-structure/ec-p02-cpu-CristhianCruzDelgado' }],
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
      directories: [{ path: 'assets/projects/operating-systems/so-infosession-CristhianCruzDelgado' }],
    },
    {
      title: 'C++ project: docserver',
      summary: 'Document server in four versions: reading files with memory mapping, serving them over TCP sockets, a configurable port and base directory, and running programs with pipes and child processes.',
      directories: [{ path: 'assets/projects/operating-systems/so-docserver-CristhianCruzDelgado' }],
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
      summary: 'Unsigned, integer and rational numbers of any size, first in base 10 and then as class templates for bases 2, 8, 10 and 16, ending in a calculator that evaluates expressions in reverse Polish notation.',
      directories: [
        { path: 'assets/projects/advanced-algorithms-and-data-structure/24-25-ayeda-p01-big-numbers-CristhianCruzDelgado' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/24-25-ayeda-p02-positional-notation-CristhianCruzDelgado' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/24-25-ayeda-p03-number-calculator-CristhianCruzDelgado' },
      ],
    },
    {
      title: 'Coursework in C++: hashing, sorting and trees',
      summary: 'Hash table with open and closed hashing and several dispersion and exploration functions, a set of quadratic and logarithmic sorting algorithms with step-by-step traces, and binary search trees and AVL trees with rotations.',
      directories: [
        { path: 'assets/projects/advanced-algorithms-and-data-structure/24-25-ayeda-p04-hash-search-CristhianCruzDelgado' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/24-25-ayeda-p05-sorting-CristhianCruzDelgado' },
        { path: 'assets/projects/advanced-algorithms-and-data-structure/24-25-ayeda-p06-trees-CristhianCruzDelgado' },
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
      files: [{ path: 'assets/projects/networks-and-distributed-systems/report-protocol-analysis-wireshark.pdf' }],
    },
    {
      title: 'Lab in pairs: network devices with GNS3',
      summary: 'Simulated networks with switches and VLANs, static routing and dynamic routing with RIP on FRR routers.',
      files: [{ path: 'assets/projects/networks-and-distributed-systems/report-network-devices-gns3.pdf' }],
      directories: [{ path: 'assets/projects/networks-and-distributed-systems/gns3-routing' }],
    },
    {
      title: 'Group project: Gopher and Gemini servers with sockets in C++',
      summary: 'TCP socket servers for the Gopher (RFC 1436) and Gemini protocols: directory menus, text and binary files, MIME types, path traversal protection and TLS for Gemini with OpenSSL.',
      directories: [{ path: 'assets/projects/networks-and-distributed-systems/rsd-sockets-protocol-server-CristhianCruzDelgado' }],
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
      files: [{ path: 'assets/projects/systems-administration/report-linux-identity-management-nfs.pdf' }],
    },
    {
      title: 'Labs: users and protection in Windows Server, and a web server video',
      summary: 'Domains, users and shared folders, a file server, and group policies with delegation of control. Also the script of a video, made in pairs, on deploying an IIS web server with HTTPS and its own certificate authority.',
      files: [
        { path: 'assets/projects/systems-administration/report-windows-users-and-protection.pdf' },
        { path: 'assets/projects/systems-administration/video-script-windows-web-server.pdf' },
      ],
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
    },
    {
      title: 'Group project: agile development of a collaborative platform',
      summary: 'Team of six. User stories with acceptance criteria and a C++ console application for project management: sign-up and login with SHA-256 password hashes, projects, documents, messages, reminders and notification preferences.',
      files: [
        { path: 'assets/projects/fundamentals-of-software-engineering/25-26-fis-p07-collaborative-platform-CristhianCruzDelgado/report-agile-development.pdf' },
        { path: 'assets/projects/fundamentals-of-software-engineering/25-26-fis-p07-collaborative-platform-CristhianCruzDelgado/user-stories.pdf' },
        { path: 'assets/projects/fundamentals-of-software-engineering/25-26-fis-p07-collaborative-platform-CristhianCruzDelgado/kanban-board-1-early.png' },
        { path: 'assets/projects/fundamentals-of-software-engineering/25-26-fis-p07-collaborative-platform-CristhianCruzDelgado/kanban-board-2-later.png' },
      ],
      directories: [{ path: 'assets/projects/fundamentals-of-software-engineering/25-26-fis-p07-collaborative-platform-CristhianCruzDelgado' }],
    },
  ],
};

const codeOfEthicsAndLegalAspects: Subject = {
  id: '225',
  name: 'Code of Ethics and Legal Aspects',
  description: 'Protection of personal data. Professional ethics. Contracting.',
  projects: [
    {
      title: 'Weekly group assignments',
      summary: 'A selection of the weekly assignments, written in a group of three.',
      files: [
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/lab01-synthetic-data-and-data-protection.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/lab02-data-ethics-in-the-metaverse.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/lab03-initial-analysis-and-technical-specifications.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/lab04-contracts.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/lab04-contracting-concept-map.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/lab05-public-tenders.pdf' },
        { path: 'assets/projects/code-of-ethics-and-legal-aspects/lab06-human-resources-quiz.pdf' },
      ],
    },
  ],
};

/** Third year */
/** First semester */

const databases: Subject = {
  id: '311',
  name: 'Databases',
  description: '[DESCRIPTION PENDING]',
  projects: [
    {
      title: 'Lab reports with Oracle: SQL queries, transactions and data definition',
      summary: 'The interactive query processor, analysis of a teaching management database, creating and loading a database, basic, multiple-table and advanced queries, transaction control and data definition.',
      files: [
        { path: 'assets/projects/databases/lab01-interactive-query-processor-basics.pdf' },
        { path: 'assets/projects/databases/lab02-teaching-management-database-analysis.pdf' },
        { path: 'assets/projects/databases/lab03-database-creation-and-loading.pdf' },
        { path: 'assets/projects/databases/lab04-basic-queries.pdf' },
        { path: 'assets/projects/databases/lab05-multiple-table-queries.pdf' },
        { path: 'assets/projects/databases/lab06-advanced-queries.pdf' },
        { path: 'assets/projects/databases/lab07-transaction-control.pdf' },
        { path: 'assets/projects/databases/lab08-data-definition.pdf' },
      ],
    },
  ],
};

const artificialIntelligence: Subject = {
  id: '312',
  name: 'Artificial Intelligence',
  description: '[DESCRIPTION PENDING]',
  projects: [
    {
      title: 'Coursework in C++: uninformed and informed search',
      summary: 'Breadth-first and depth-first search on weighted graphs, and A* with Manhattan and Euclidean heuristics to cross a maze, also when the maze changes while the agent moves through it.',
      files: [{ path: 'assets/projects/artificial-intelligence/25-26-ia-p02-informed-search-CristhianCruzDelgado/p02-report.pdf' }],
      directories: [
        { path: 'assets/projects/artificial-intelligence/25-26-ia-p01-uninformed-search-CristhianCruzDelgado' },
        { path: 'assets/projects/artificial-intelligence/25-26-ia-p02-informed-search-CristhianCruzDelgado' },
      ],
    },
    {
      title: 'Lab report: k-means clustering',
      summary: 'A k-means implementation written from scratch and compared with the scikit-learn one, with a study of its sensitivity to initialization and to local minima.',
      files: [{ path: 'assets/projects/artificial-intelligence/lab04-1-k-means-clustering-report.pdf' }],
    },
    {
      title: 'Presentation: OpenAI Microscope and Sora',
      summary: 'Purpose, learning model and an example of use of two OpenAI tools: Microscope, which visualizes the neurons of vision models, and Sora, which generates video.',
      files: [{ path: 'assets/projects/artificial-intelligence/lab04-3-openai-microscope-and-sora-presentation.pdf' }],
    },
  ],
};

const humanComputerInteractionSystems: Subject = {
  id: '313',
  name: 'Human-Computer Interaction Systems',
  description: '[DESCRIPTION PENDING]',
  projects: [
    {
      title: 'Group project: UX design of an accessible tourist guide for Tenerife',
      summary: 'Team of four. Kickoff and UX research with benchmarking, interviews and an empathy map, discovery with a Lean UX canvas and an opportunity map, definition with user journeys and flows, prototyping, and a final video and presentation.',
      files: [
        { path: 'assets/projects/human-computer-interaction-systems/sipc-ux-project-accessible-tenerife-guide-CristhianCruzDelgado/05-final-delivery/final-delivery.pdf' },
        { path: 'assets/projects/human-computer-interaction-systems/sipc-ux-project-accessible-tenerife-guide-CristhianCruzDelgado/04-video/final-presentation.pdf' },
        { path: 'assets/projects/human-computer-interaction-systems/sipc-ux-project-accessible-tenerife-guide-CristhianCruzDelgado/04-video/accessible-tenerife-guide-video.mp4' },
      ],
      directories: [{ path: 'assets/projects/human-computer-interaction-systems/sipc-ux-project-accessible-tenerife-guide-CristhianCruzDelgado' }],
    },
    {
      title: 'Group project: tangible interface prototype in Figma',
      summary: 'Accessible prototype with a home screen, a form and more connected screens, presented in an explanatory video. Made in a group of three.',
      files: [
        { path: 'assets/projects/human-computer-interaction-systems/tangible-interface-prototyping.pdf' },
        { path: 'assets/projects/human-computer-interaction-systems/tangible-interface-prototype-video.mp4' },
      ],
    },
    {
      title: 'Group project: hand tracking code walkthrough',
      summary: 'Video that explains the code of lab 3, built with MediaPipe hand tracking, Pygame and Pymunk.',
      files: [{ path: 'assets/projects/human-computer-interaction-systems/hand-tracking-code-walkthrough.mp4' }],
    },
    {
      title: 'Group reports: voice interaction and web accessibility',
      summary: 'Analysis of a voice assistant skill from the point of view of cognitive, visual, hearing, motor and emotional diversity, with an improved interaction flow, and a web accessibility report on ull.es. Made in a group of three.',
      files: [
        { path: 'assets/projects/human-computer-interaction-systems/voice-interaction-analysis.pdf' },
        { path: 'assets/projects/human-computer-interaction-systems/web-accessibility-report-ull-es.pdf' },
      ],
    },
    {
      title: 'FuturUX: analysis of the film Elysium',
      summary: 'Users, needs and technologies of the film Elysium (2013), and how the design of its interfaces reflects inequality.',
      files: [{ path: 'assets/projects/human-computer-interaction-systems/futurux-elysium-film-analysis.pdf' }],
    },
  ],
};

const programmingLanguagesAndParadigms: Subject = {
  id: '314',
  name: 'Programming Languages and Paradigms',
  description: '[DESCRIPTION PENDING]',
  projects: [
    {
      title: 'Coursework in Ruby, C++, Haskell and Prolog: tools, paradigms and methodologies',
      summary: 'Git branch reorganization and the Ruby toolchain, one statistics program written in imperative, functional and logic languages, unit testing and test-driven development, and a documented Ruby gem.',
      directories: [
        { path: 'assets/projects/programming-languages-and-paradigms/25-26-lpp-p03-git-branch-reorganization-CristhianCruzDelgado' },
        { path: 'assets/projects/programming-languages-and-paradigms/25-26-lpp-p04-programming-paradigms-CristhianCruzDelgado' },
        { path: 'assets/projects/programming-languages-and-paradigms/25-26-lpp-p05-methodologies-CristhianCruzDelgado' },
        { path: 'assets/projects/programming-languages-and-paradigms/25-26-lpp-p06-libraries-CristhianCruzDelgado' },
      ],
    },
    {
      title: 'Coursework in Ruby: a domain-specific language for surgical services',
      summary: 'A Ruby gem in four versions: inheritance, polymorphism and comparison, functional programming with blocks and closures, and a metaprogrammed DSL that builds surgical services with their operating rooms, equipment and staff. Tested with RSpec.',
      directories: [{ path: 'assets/projects/programming-languages-and-paradigms/25-26-lpp-p07-dsl-CristhianCruzDelgado' }],
    },
  ],
};

const informaticProjectManagement: Subject = {
  id: '315',
  name: 'Informatic Project Management',
  description: '[DESCRIPTION PENDING]',
  projects: [
    {
      title: 'Group project: PRADON, smart sensing for university spaces',
      summary: 'Team of five. Research on sensors and costs, project charter, project management plan and ProjectLibre schedule for a sensor network that monitors air quality, radon and energy use in the spaces of the Universidad de La Laguna.',
      files: [
        { path: 'assets/projects/informatic-project-management/lab03-sic-ull-project-research.pdf' },
        { path: 'assets/projects/informatic-project-management/project-charter.pdf' },
        { path: 'assets/projects/informatic-project-management/project-management-plan.pdf' },
        { path: 'assets/projects/informatic-project-management/pradon-project-schedule.pod' },
      ],
    },
  ],
};

/** Second semester */

const languageProcessors: Subject = {
  id: '321',
  name: 'Language Processors',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const algorithmDesignAndAnalysis: Subject = {
  id: '322',
  name: 'Algorithm Design and Analysis',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const interactiveApplicationProgramming: Subject = {
  id: '323',
  name: 'Interactive Application Programming',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const advancedArtificialIntelligence: Subject = {
  id: '324',
  name: 'Advanced Artificial Intelligence',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const intelligentDataProcessing: Subject = {
  id: '325',
  name: 'Intelligent Data Processing',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

/** Fourth year */
/** First semester */

const computerVision: Subject = {
  id: '411',
  name: 'Computer Vision',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const computationalRobotics: Subject = {
  id: '412',
  name: 'Computational Robotics',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const intelligentInterfaces: Subject = {
  id: '413',
  name: 'Intelligent Interfaces',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const intelligentSystems: Subject = {
  id: '414',
  name: 'Intelligent Systems',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
    },
  ],
};

const computationalComplexity: Subject = {
  id: '415',
  name: 'Computational Complexity',
  description: '',
  projects: [
    {
      title: 'Weekly assignments and exercises',
      summary: 'No content recorded.',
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
