<?php
/**
 * @brief CaMykS version 2, CMS master class.
 * @details Engine / Master Library
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 2.0pre63
 * @date Creation: Feb 2017
 * @date Modification: Nov 2026
 * @copyright 2017 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2;

/**
 * @def CAMYKS_MODE_VISIT
 */
define('CAMYKS_MODE_VISIT',     0);

/**
 * @def CAMYKS_MODE_ADMIN
 */
define('CAMYKS_MODE_ADMIN',     1);

/**
 * @def CAMYKS_MODE_REQUEST
 */
define('CAMYKS_MODE_REQUEST',   2);

/**
 * @def CAMYKS_MODE_MANAGER
 */
define('CAMYKS_MODE_MANAGER',   3);

/**
 * @def CAMYKS_MODE_INSTALL
 */
define('CAMYKS_MODE_INSTALL',   4);

/**
 * CaMykS class.
 */
final class CaMykS {
    /**
     * @var integer $mode
     * @brief CaMykS current mode.
     */
    private int $mode;

    /**
     * @var array $engineConfiguration
     * @brief CaMykS configuration.
     */
    private array $engineConfiguration = array();

    /**
     * @var array $websiteConfiguration
     * @brief Website configuration.
     */
    private array $websiteConfiguration = array();

    /**
     * @var array $plugins
     * @brief Loaded plugins.
     */
    private array $plugins = array('Components'=>array(), 'Modules'=>array(), 'Templates'=>array(), 'Themes'=>array(), 'Utilities'=>array());

    /**
     * @var array $systemPlugins
     * @brief System required plugins name.
     */
    private array $systemPlugins = array(
        array('Name'=>'SystemPluginManager', 'Type'=>'Module', 'Location'=>'System'),
        array('Name'=>'SystemLogManager', 'Type'=>'Module', 'Location'=>'System'),
        array('Name'=>'SystemSessionManager', 'Type'=>'Module', 'Location'=>'System'),
        array('Name'=>'SystemFileStorageManager', 'Type'=>'Module', 'Location'=>'System'),
    );

    /**
     * @var float $startMicroTime
     * @brief Store CaMykS starting microtime
     */
    private float $startMicroTime;

    /**
     * @var DatabaseConnector|null $databaseConnection
     * @brief Website, main database connection.
     */
    private ?DatabaseConnector $databaseConnection = null;

    /**
     * @var array $openedDBConnections
     * @brief CaMykS opened database connections.
     */
    private array $openedDBConnections = array();

    /**
     * @var array $eventsHandlers
     * @brief CaMykS event handlers.
     */
    private array $eventsHandlers = array(
        'onInitialise'      => array(),
        'onVisitPageLoad'   => array(),
        'onVisitBodyOpen'   => array(),
        'onVisitBodyClose'  => array(),
        'onAdminPageLoad'   => array(),
        'onAdminBodyOpen'   => array(),
        'onAdminBodyClose'  => array(),
        'onTerminate'       => array(),
    );

    /**
     * @var array|null $accessibilityFolders
     * @brief List of accessible folders.
     */
    private ?array $accessibilityFolders = null;

    /**
     * @var boolean $falseRef
     * @brief CaMykS false value as reference.
     */
    private bool $falseRef = false;

    /* Mark: Language variables */

    /**
     * @var Object $currentLanguage
     * @brief Optimised language currently used.
     */
    private ?Language $currentLanguage = null;

    /**
     * @var array $locales
     * @brief List of all available locales.
     */
    private array $locales = array();

    /**
     * @var array $loadedLocales
     * @brief List all loaded locale files.
     */
    private array $loadedLocales = array();

    /* Mark: Data */

    /**
     * @var array $assetData
     * @brief Stores loaded asset data.
     */
    private array $assetData = array();

    /**
     * @var array $pageParams
     * @brief Stores current visit page parameters.
     */
    private array $pageParams = array();

    /* Mark: URLs and paths */

    /**
     * @var string $CaMykSPath
     * @brief CaMykS path.
     */
    private string $CaMykSPath;

    /**
     * @var string $websitePath
     * @brief Website path.
     */
    private string $websitePath;

    /**
     * @var string $websiteURL
     * @brief Website URL.
     */
    private string $websiteURL;

    /**
     * @var string $corePluginLink
     * @brief Symbolic link to core plugin folder
     */
    private string $corePluginLink = 'CorePlugins';

    /**
     * @var string $sharedPluginLink
     * @brief Symbolic link to shared plugin folder
     */
    private string $sharedPluginLink = 'SharedPlugins';

    /**
     * @var string $coreAssetLink
     * @brief Symbolic link to core asset folder
     */
    private string $coreAssetLink = 'CoreAssets';

    /* Mark: Links to internal object libraries */

    /**
     * @var Bench|null $bench
     * @brief CaMykS internal bench object.
     */
    private ?Bench $bench = null;

    /**
     * @var ErrorHandler|null $errorHandler
     * @brief CaMykS internal error handler.
     */
    private ?ErrorHandler $errorHandler = null;

    /**
     * @var HTMLPage $HTMLPage
     * @brief Main HTML page.
     */
    private HTMLPage $HTMLPage;

    /**
     * @var LocalStorage $localStorage
     * @brief Local storage object.
     */
    private LocalStorage $localStorage;

    /* Mark: Links to plugins */

    /**
     * @var Theme|null $currentTheme
     * @brief Link to current theme used in CaMykS.
     */
    private ?Theme $currentTheme = null;

    /**
     * @var Template|null $currentTemplate
     * @brief Link to current template used in CaMykS.
     */
    private ?Template $currentTemplate = null;

    /**
     * @var Plugin|null $currentModule
     * @brief Link to current module or special plugin.
     */
    private ?Plugin $currentModule = null;

    /**
     * @var mixed $layoutContext
     * @brief Selected layout context.
     */
    private mixed $layoutContext = null;

    /**
     * Class constructor.
     * @param array $configuration
     * @return void
     */
    public function __construct(array $configuration=array()) {
        /* Define website configuration */
        $this->websiteConfiguration = $configuration;

        /* Set start microtime value */
        $this->startMicroTime = microtime(true);

        /* Register shutdown internal function */
        register_shutdown_function(array($this, 'terminate'));
    }

    /* Mark: CaMykS magic methods */

    /**
     * Makes some variables accessible in read-only
     * @param string $variableName
     * @return mixed
     */
    public function __get(string $variableName): mixed {
        /* Temporary edit to find occurences */
        if (in_array($variableName, array('name', 'version', 'versionMajor', 'versionMinor', 'lastModificationDate', 'CMSWebsiteURL', 'libraryExtension', 'layoutExtension'))) {
            $this->trigger_error('CaMykS', 0, $variableName.' is unknown', '');
            return null;
        }

        if ($variableName === 'LocalStorage')
            return $this->localStorage;
        if (in_array($variableName, array('mode', 'databaseConnection', 'currentLanguage', 'currentTheme', 'currentTemplate', 'currentModule', 'HTMLPage', 'localStorage', 'errorHandler', 'corePluginLink', 'sharedPluginLink', 'coreAssetLink')))
            return $this->$variableName;

        return null;
    }

    /* Mark: CaMykS main method */

    /**
     * Execute CaMykS engine.
     * @param integer $mode to run
     * @return void
     */
    public function execute(int $mode): void {
        /* Store mode */
        $this->mode = $mode;

        /* Initialise */
        $this->initialise();

        /* Display */
        $this->display();

        /* Close */
        //$this->close();
    }

    /* Mark: CaMykS main sub methods */

    /**
     * Initialise CaMykS.
     * @return void
     */
    private function initialise(): void {
        /* Initialise engine */
        $this->initialise_engine();

        /* Run onInitialise event handlers */
        $this->run_eventHandlers('onInitialise');

        /* Add bench step */
        $this->bench->add_step('CaMykS initialise mode.');

        /* Create HTML page */
        $this->HTMLPage = new HTMLPage();

        /* Initialise mode */
        switch ($this->mode) {
            case CAMYKS_MODE_VISIT:
                $this->initialise_visit();
                break;
            case CAMYKS_MODE_ADMIN:
                $this->initialise_admin();
                break;
            case CAMYKS_MODE_REQUEST:
                $this->initialise_request();
                break;
            case CAMYKS_MODE_MANAGER:
                $this->initialise_manager();
                break;
            case CAMYKS_MODE_INSTALL:
                $this->initialise_install();
                break;
        }
    }

    /**
     * Display CaMykS.
     * @return void
     */
    private function display(): void {

        /* Add bench step */
        $this->bench->add_step('CaMykS display mode.');

        /* Write HTML page header */
        $this->HTMLPage->write_header();

        /* Display mode */
        switch ($this->mode) {
            case CAMYKS_MODE_VISIT:
                $this->display_visit();
                break;
            case CAMYKS_MODE_ADMIN:
                $this->display_admin();
                break;
            case CAMYKS_MODE_REQUEST:
                $this->display_request();
                break;
            case CAMYKS_MODE_MANAGER:
                $this->display_manager();
                break;
            case CAMYKS_MODE_INSTALL:
                $this->display_install();
                break;
        }
    }

    /**
     * Close CaMykS.
     * @return void
     */
    public function close(): void {
        /* Kill processus to call terminate through registered shutdown function */
        die();
    }

    /**
     * Terminate CaMykS.
     * @return void
     */
    public function terminate(): void {
        /* Add bench step */
        if (!is_null($this->bench)) $this->bench->add_step('CaMykS terminate.');

        /* Close database connections */
        $this->close_databaseConnections();

        /* Run onTerminate event handlers */
        $this->run_eventHandlers('onTerminate');

        /* Export errorHandler result */
        if (!is_null($this->errorHandler) && $this->errorHandler !== false)
            $this->errorHandler->export();

        /* Export bench result */
        if (!is_null($this->bench)) $this->bench->export();

        /* Write HTML page footer */
        if (isset($this->HTMLPage))
            $this->HTMLPage->write_footer();
    }

    /* Mark: CaMykS initialisation methods */

    /**
     * Initialise engine.
     * @return void
     */
    private function initialise_engine(): void {
        /* Set up CaMykS files path */
        $this->CaMykSPath = dirname(__FILE__);

        /* Set up website files path */
        $this->websitePath = getcwd();

        /* Load CaMykS configuration */
        require_once $this->CaMykSPath.'/Core/Configuration/CaMykS.php.inc';

        /* Check if website is installed */
        if (in_array($this->mode, array(CAMYKS_MODE_VISIT, CAMYKS_MODE_ADMIN, CAMYKS_MODE_REQUEST)) and $this->get_configValue('Website_Status') == 0)
            $this->mode = CAMYKS_MODE_INSTALL;
        elseif ($this->mode === CAMYKS_MODE_INSTALL and $this->get_configValue('Website_Status') !== 0)
            $this->mode = CAMYKS_MODE_VISIT;

        /* Load first libraries */
        $this->load_engineFirstLibraries();

        /* Load errorhandler object */
        $this->errorHandler = new ErrorHandler();

        /* Load engine configuration */
        $this->load_configuration('Engine');

        /* Define time zone */
        date_default_timezone_set($this->get_configValue('Engine_TimeZone', 'Europe/Paris'));

        /* Define encoding */
        $this->define_encoding();

        /* Load libraries */
        $this->load_engineLibraries();

        /* Load main dictionary */
        $this->load_engineLocales('');

        /* Load generic units dictionary */
        $this->load_engineLocales('Generic/Units');

        /* Check server requirements */
        $this->check_serverRequirements();

        /* Load bench object */
        $this->bench = new Bench();
        $this->bench->start('CaMykS loading.', $this->startMicroTime);

        /* Load local storage object */
        $this->localStorage = new LocalStorage();
    }

    /**
     * Initialise visit mode.
     * @return void
     */
    private function initialise_visit(): void {
        /* Load visit configuration */
        $this->load_configuration('Visit');

        /* Set up base URL */
        $this->define_baseURL($this->get_configValue('Visit_SSL'));

        /* Start session */
        session_set_cookie_params(array(
            'Lifetime'  => $this->get_configValue('Engine_SessionLifetime', 24)*60,
            'Path'      => (parse_url($this->websiteURL, PHP_URL_PATH) ?: '').'/',
            'Domain'    => parse_url($this->websiteURL, PHP_URL_HOST),
            'Secure'    => $this->get_configValue('Visit_SSL'),
            'HttpOnly'  => "1",
            'SameSite'  => $this->get_configValue('Engine_SessionSameSite', "Strict"),
        ));
        session_start();

        /* Make common initialisation */
        $this->initialise_common();



        /* Run onVisitPageLoad event handlers */
        $this->run_eventHandlers('onVisitPageLoad');
    }

    /**
     * Initialise admin mode.
     * @return void
     */
    private function initialise_admin(): void {
        /* Load admin configuration */
        $this->load_configuration('Admin');

        /* Set up base URL */
        $this->define_baseURL($this->get_configValue('Admin_SSL'));

        /* Start session */
        session_set_cookie_params(array(
            'Lifetime'  =>  $this->get_configValue('Engine_SessionLifetime', 24)*60,
            'Path'      => (parse_url($this->websiteURL, PHP_URL_PATH) ?: '').'/',
            'Domain'    => parse_url($this->websiteURL, PHP_URL_HOST),
            'Secure'    => $this->get_configValue('Admin_SSL'),
            'HttpOnly'  => "1",
            'SameSite'  => $this->get_configValue('Engine_SessionSameSite', "Strict"),
        ));
        session_start();

        /* Make common initialisation */
        $this->initialise_common();

        /* Load admin locales */
        $this->load_engineLocales('Admin', 'Admin', $this->currentLanguage);

        /* Load template */
        $this->currentTemplate = &$this->get_template('AdminPage', true, 'System');
        $this->currentTemplate->initialise();

        /* Load theme */
        $this->currentTheme = &$this->get_theme($this->get_configValue('Admin_Theme'), true);
        $this->currentTheme->initialise();
        $this->currentTheme->load_adminStyleFiles();

        /* Run onAdminPageLoad event handlers */
        $this->run_eventHandlers('onAdminPageLoad');

        /* Check if admin user is logged in */
        if (!$this->check_adminUser() or http_getStringRequest('AdminAction') === 'Logout') {
            /* Load and initialise admin login utility plugin */
            $loginPlugin = $this->get_configValue('DefaultPlugin_AdminLogin', 'System:CaMykSAdminLogin');
            $this->currentModule = &$this->get_utility($loginPlugin, true);
            if ($this->currentModule !== false) {
                $this->currentModule->initialise();
            }
        } else {
            /* Enable action bar in template */
            $this->currentTemplate->enable_actionBar();

            /* Check for requested admin module */
            $moduleName = http_getStringRequest('module', http_getStringRequest('AdminModule', ''));

            if ($moduleName !== '') {
                /* Load requested module */
                $this->currentModule = &$this->get_module($moduleName, true);
                if ($this->currentModule !== false) {
                    $this->currentModule->initialise();
                }
            } else {
                /* Load default admin control panel */
                $controlPanel = $this->get_configValue('DefaultPlugin_AdminControlPanel', 'System:CaMykSAdminControlPanel');
                $this->currentModule = &$this->get_utility($controlPanel, true);
                if ($this->currentModule !== false) {
                    $this->currentModule->initialise();
                }
            }
        }
    }

    /**
     * Execute common initialisation from visit and admin mode, can eventually be called from request mode.
     * @return void
     */
    public function initialise_common(): void {
        /* Initialise database connection */
        $this->load_mainDatabaseConnection();

        /* Load system plugins */
        $this->load_systemPlugins();

        /* Load website plugins */
        $this->load_websitePlugins();

        /* Check plugins for updates */
        $this->check_pluginUpdates();

        /* Load client session */

    }

    /**
     * Initialise request mode.
     * @return void
     */
    private function initialise_request(): void {

    }

    /**
     * Initialise manager mode.
     * @return void
     */
    private function initialise_manager(): void {
        /* Load manager configuration */
        $this->load_configuration('Manager');

        /* Set up base URL */
        $this->define_baseURL($this->get_configValue('Manager_SSL'));

        /* Start session */
        session_set_cookie_params(array(
            'Lifetime' => $this->get_configValue('Engine_SessionLifetime', 24)*60,
            'Secure' => $this->get_configValue('Manager_SSL'),
            'HttpOnly' => "1",
            'SameSite' => "Strict",
        ));
        session_start();

        /* Update folder links */
        $this->corePluginLink = 'Core/Plugins/';
        $this->sharedPluginLink = 'Plugins/';
        $this->coreAssetLink = 'Core/Assets/';

        /* Update accessibility folders */
        $this->add_managerAccessibilityFolders();

        /* Load language */
        $this->load_currentLanguage();

        /* Load manager plugin */
        $this->currentModule = &$this->get_utility('CaMykSManager', true, 'System');

        /* Load template */
        $this->currentTemplate = &$this->get_template('AdminPage', true, 'System');
        $this->currentTemplate->initialise();

        /* Load theme */
        $this->currentTheme = &$this->get_theme($this->get_configValue('Manager_Theme'), true);
        $this->currentTheme->initialise();
        $this->currentTheme->load_adminStyleFiles();

        /* Initialise manager */
        $this->currentModule->initialise();
    }

    /**
     * Initialise install mode.
     * @return void
     */
    private function initialise_install(): void {
        /* Load admin configuration */
        $this->load_configuration('Visit');

        /* Set up base URL */
        $this->define_baseURL($this->get_configValue('Visit_SSL'));

        /* Start session */
        session_set_cookie_params(array(
            'Lifetime' => $this->get_configValue('Engine_SessionLifetime', 24)*60,
            'Secure' => $this->get_configValue('Visit_SSL'),
            'HttpOnly' => "1",
            'SameSite' => "Strict",
        ));
        session_start();

        /* Load language */
        $this->load_currentLanguage();

        /* Load installer plugin */
        $this->currentModule = &$this->get_utility('CaMykSInstaller', true, 'System');

        /* Load template */
        $this->currentTemplate = &$this->get_template('AdminPage', true, 'System');
        $this->currentTemplate->initialise();

        /* Load theme */
        $this->currentTheme = &$this->get_theme('CaMykSStyle', true);
        $this->currentTheme->initialise(array('FileMode'=>'Inserted'));
        $this->currentTheme->load_adminStyleFiles('Inserted');

        /* Initialise installer */
        $this->currentModule->initialise();
    }

    /* Mark: CaMykS display methods */

    /**
     * Display visit mode.
     * @return void
     */
    private function display_visit(): void {
        /* Run onVisitBodyOpen event handlers */
        $this->run_eventHandlers('onVisitBodyOpen');

        /* Display template main layout */
        $this->currentTemplate->display();

        /* Run onVisitBodyClose event handlers */
        $this->run_eventHandlers('onVisitBodyClose');
    }

    /**
     * Display admin mode.
     * @return void
     */
    private function display_admin(): void {
        /* Run onAdminBodyOpen event handlers */
        $this->run_eventHandlers('onAdminBodyOpen');

        /* Display template main layout */
        $this->currentTemplate->display();

        /* Run onAdminBodyClose event handlers */
        $this->run_eventHandlers('onAdminBodyClose');
    }

    /**
     * Display visit mode.
     * @return void
     */
    private function display_request(): void {

    }

    /**
     * Display manager mode.
     * @return void
     */
    private function display_manager(): void {
        /* Display template main layout */
        $this->currentTemplate->display();
    }

    /**
     * Display install mode.
     * @return void
     */
    private function display_install(): void {
        /* Display template main layout */
        $this->currentTemplate->display();
    }

    /* Mark: CaMykS display sub methods */

    /**
     * Display template slot content.
     * @param integer $slotIndex
     * @return void
     */
    public function display_templateSlotContent(int $slotIndex): void {
        /* Display mode */
        switch ($this->mode) {
            case CAMYKS_MODE_VISIT:
                /* Display module */

                break;
            case CAMYKS_MODE_ADMIN:
                /* Check if user is logged in or login module is active */
                if (!$this->check_adminUser() and !is_null($this->currentModule)) {
                    $this->currentModule->display();
                } else {
                    /* Display admin module or control panel */
                    $this->currentModule?->display();
                }
                break;
            case CAMYKS_MODE_REQUEST:
                /* */

                break;
            case CAMYKS_MODE_MANAGER:
            case CAMYKS_MODE_INSTALL:
                /* Display current module */
                $this->currentModule?->display();

                break;
        }
    }

    /* Mark: Configuration related methods */

    /**
     * Load configuration.
     * @param string $configFile
     * @return void
     */
    public function load_configuration(string $configFile): void {
        /* Load engine configuration file */
        $config = new ConfigurationFile($configFile, 'Engine');
        $this->engineConfiguration = array_merge($this->engineConfiguration, $config->export());

        /* Load website configuration file */
        $config = new ConfigurationFile($configFile, 'Website');
        if ($this->mode !== CAMYKS_MODE_MANAGER and $this->get_configValue('Website_Status') !== 0)
            $this->websiteConfiguration = array_merge($this->websiteConfiguration, $config->export());
    }

    /**
     * Return configuration value.
     * @param string $name
     * @param mixed $default
     * @return mixed
     */
    public function get_configValue(string $name, mixed $default=null): mixed {
        /* Check website configuration */
        if (isset($this->websiteConfiguration[$name]) and !is_null($this->websiteConfiguration[$name]))
            return $this->websiteConfiguration[$name];

        /* Check CaMykS configuration */
        if (isset($this->engineConfiguration[$name]) and !is_null($this->engineConfiguration[$name]))
            return $this->engineConfiguration[$name];

        /* Return default value */
        return $default;
    }

    /**
     * Define or update temporary configuration value.
     * @param string $name
     * @param mixed $value
     * @return void
     */
    public function set_configValue(string $name, mixed $value): void {
        $this->websiteConfiguration[$name] = $value;
    }

    /* Mark: Session related method */

    /**
     * Save variable to session.
     * @param string $name
     * @param mixed $value
     * @return void
     */
    public function set_sessionValue(string $name, mixed $value=''): void {
        $_SESSION[$this->get_configValue('Website_Name').'_'.$name] = $value;
    }

    /**
     * Return variable from session.
     * @param string $name
     * @param mixed $default
     * @return mixed
     */
    public function get_sessionValue(string $name, mixed $default=null): mixed {
        /* Set up session variable */
        $var = $this->get_configValue('Website_Name').'_'.$name;

        /* Return value */
        return isset($_SESSION[$var]) ? $_SESSION[$var] : $default;
    }

    /**
     * Delete variable from session.
     * @param string $name
     * @return void
     */
    public function delete_sessionValue(string $name): void {
        /* Set up session variable */
        $var = $this->get_configValue('Website_Name').'_'.$name;

        /* Check it exists */
        if (!isset($_SESSION[$var]))
            return;

        /* Delete it */
        unset($_SESSION[$var]);
    }

    /**
     * Return and delete variable frem session.
     * @param string $name
     * @param mixed $default
     * @return mixed
     */
    public function pop_sessionValue(string $name, mixed $default=null): mixed {
        /* Set up session variable */
        $var = $this->get_configValue('Website_Name').'_'.$name;

        /* Check it exists */
        if (!isset($_SESSION[$var]))
            return $default;

        /* Get it */
        $v = $_SESSION[$var];

        /* Delete it */
        unset($_SESSION[$var]);

        /* Return value */
        return $v;
    }

    /* Mark: Admin user session methods */

    /**
     * Check if an admin user is currently logged in.
     * @return boolean
     */
    public function check_adminUser(): bool {
        return !empty($this->get_sessionValue('Admin_User'));
    }

    /**
     * Return current admin user data or null.
     * @return array|null
     */
    public function get_adminUser(): ?array {
        return $this->get_sessionValue('Admin_User');
    }

    /**
     * Return current admin user ID.
     * @return integer
     */
    public function get_adminUserId(): int {
        $user = $this->get_adminUser();
        return is_array($user) ? (int)($user['id'] ?? 0) : 0;
    }

    /* Mark: Page parameters methods */

    /**
     * Set all current page parameters.
     * @param array $params
     * @return void
     */
    public function set_pageParams(array $params=array()): void {
        $this->pageParams = $params;
    }

    /**
     * Set or update a single page parameter.
     * @param string $name
     * @param mixed $value
     * @return void
     */
    public function set_pageParam(string $name, mixed $value=null): void {
        $this->pageParams[$name] = $value;
    }

    /**
     * Return all current page parameters.
     * @return array
     */
    public function get_pageParams(): array {
        return $this->pageParams;
    }

    /**
     * Return a single page parameter value.
     * @param string $name
     * @param mixed $default
     * @return mixed
     */
    public function get_pageParam(string $name, mixed $default=null): mixed {
        return array_key_exists($name, $this->pageParams) ? $this->pageParams[$name] : $default;
    }

    /* Mark: Library related methods */

    /**
     * Load given library.
     * @param string $library
     * @param string $folder
     * @return boolean success
     */
    public function load_library(string $library, string $folder=''): bool {
        /* Define file */
        $file = 'Core/Libraries/'.($folder == '' ? '' : $folder.'/').$library.'.php.inc';

        /* Check file */
        if (!$this->check_engineFileExists($file))
            return false;

        /* Load library */
        require_once($this->get_engineFileFullPath($file));
        return true;
    }

    /**
     * Autoload on-demand object libraries (such as Component subtypes).
     * @param string $className
     * @return void
     */
    public function autoload_objectLibrary(string $className): void {
        /* Check class belongs to CaMykS2 namespace */
        if (!str_starts_with($className, 'CaMykS2\\'))
            return;

        $shortName = substr($className, strlen('CaMykS2\\'));

        /* Check for Component subtype libraries (e.g. AuthSSOComponent -> Component/AuthSSO) */
        if ($shortName !== 'Component' and str_ends_with($shortName, 'Component') and strpos($shortName, '\\') === false) {
            $componentSubType = substr($shortName, 0, -strlen('Component'));
            $this->load_library('Component/'.$componentSubType, 'Objects');
        }
    }

    /**
     * Load engine libraries.
     * @return void
     */
    private function load_engineFirstLibraries(): void {
        /* Load tool libraries */
        $this->load_library('folder', 'Tools');
        $this->load_library('file', 'Tools');

        /* Load object libraries */
        $this->load_library('CaMykSLibrary', 'Objects');
        $this->load_library('ConfigurationFile', 'Objects');
        $this->load_library('File', 'Objects');
        $this->load_library('Language', 'Objects');
        $this->load_library('Error', 'Objects');
        $this->load_library('ErrorHandler', 'Objects');
    }

    /**
     * Load engine libraries.
     * @return void
     */
    private function load_engineLibraries(): void {
        /* Start capturing extra code in live mode */
        if ($this->get_configValue('Website_Status') == false)
            ob_start();

        /* Load tool libraries */
        $this->load_library('array', 'Tools');
        $this->load_library('client', 'Tools');
        $this->load_library('country', 'Tools');
        $this->load_library('currency', 'Tools');
        $this->load_library('date', 'Tools');
        $this->load_library('email', 'Tools');
        $this->load_library('file', 'Tools');
        $this->load_library('html', 'Tools');
        $this->load_library('http', 'Tools');
        $this->load_library('language', 'Tools');
        $this->load_library('network', 'Tools');
        $this->load_library('password', 'Tools');
        $this->load_library('phone', 'Tools');
        $this->load_library('php', 'Tools');
        $this->load_library('server', 'Tools');
        $this->load_library('string', 'Tools');
        $this->load_library('url', 'Tools');
        $this->load_library('util', 'Tools');

        /* Load parent object libraries */
        $this->load_library('Plugin', 'Objects');
        $this->load_library('PluginLibrary', 'Objects');
        $this->load_library('PluginLibraryAttribute', 'Objects');

        /* Load object libraries */
        $this->load_library('Bench', 'Objects');
        $this->load_library('DatabaseConnector', 'Objects');
        $this->load_library('DatabaseDriverInterface', 'Objects');
        $this->load_library('DatabaseQuery', 'Objects');
        $this->load_library('DatabaseQueryWhereCondition', 'Objects');
        $this->load_library('Component', 'Objects');
        $this->load_library('HTMLForm', 'Objects');
        $this->load_library('HTMLFormInput', 'Objects');
        $this->load_library('HTMLPage', 'Objects');
        $this->load_library('HTTPRequest', 'Objects');
        $this->load_library('LocalStorage', 'Objects');

        /* Register autoloader for on-demand object subtype libraries */
        spl_autoload_register(array($this, 'autoload_objectLibrary'));
        $this->load_library('Module', 'Objects');
        $this->load_library('Module/Admin', 'Objects');
        $this->load_library('Module/Content', 'Objects');
        $this->load_library('Module/Tool', 'Objects');
        $this->load_library('ModuleLibrary', 'Objects');
        $this->load_library('PluginConfiguration', 'Objects');
        $this->load_library('RequestAnswer', 'Objects');
        $this->load_library('Template', 'Objects');
        $this->load_library('Theme', 'Objects');

        /* Load ModuleLibrary object libraries */
        $this->load_library('ModuleLibrary/Child', 'Objects');
        $this->load_library('ModuleLibrary/Simple', 'Objects');
        $this->load_library('ModuleLibrary/Managed', 'Objects');
        $this->load_library('ModuleLibrary/ManagedIdentifiable', 'Objects');
        $this->load_library('ModuleLibrary/ManagedSortable', 'Objects');
        $this->load_library('ModuleLibrary/Workflow', 'Objects');
        $this->load_library('ModuleLibrary/Content', 'Objects');
        $this->load_library('ModuleLibrary/WorkflowContent', 'Objects');
        $this->load_library('ModuleLibrary/ObjectAssociation', 'Objects');

        /* Load BuiltIn ModuleLibrary object libraries */
        $this->load_library('ModuleLibrary/BuiltIn/Category', 'Objects');
        $this->load_library('ModuleLibrary/BuiltIn/Article', 'Objects');
        $this->load_library('ModuleLibrary/BuiltIn/Person', 'Objects');

        /* Load PluginLibraryAttribute simple object libraries */
        $this->load_library('PluginLibraryAttribute/Blob', 'Objects');
        $this->load_library('PluginLibraryAttribute/Date', 'Objects');
        $this->load_library('PluginLibraryAttribute/Float', 'Objects');
        $this->load_library('PluginLibraryAttribute/Integer', 'Objects');
        $this->load_library('PluginLibraryAttribute/Text', 'Objects');

        /* Load PluginLibraryAttribute advanced object libraries */
        $this->load_library('PluginLibraryAttribute/Boolean', 'Objects');
        $this->load_library('PluginLibraryAttribute/Color', 'Objects');
        $this->load_library('PluginLibraryAttribute/Duration', 'Objects');
        $this->load_library('PluginLibraryAttribute/EmailAddress', 'Objects');
        $this->load_library('PluginLibraryAttribute/IPAddress', 'Objects');
        $this->load_library('PluginLibraryAttribute/ListItem', 'Objects');
        $this->load_library('PluginLibraryAttribute/Name', 'Objects');
        $this->load_library('PluginLibraryAttribute/ObjectId', 'Objects');
        $this->load_library('PluginLibraryAttribute/PageId', 'Objects');
        $this->load_library('PluginLibraryAttribute/Password', 'Objects');
        $this->load_library('PluginLibraryAttribute/Phone', 'Objects');
        $this->load_library('PluginLibraryAttribute/Price', 'Objects');
        $this->load_library('PluginLibraryAttribute/UniqueId', 'Objects');
        $this->load_library('PluginLibraryAttribute/URL', 'Objects');
        $this->load_library('PluginLibraryAttribute/Version', 'Objects');

        /* Build object from libraries */
        $this->localStorage = new LocalStorage();

        /* Load site libraries */
        if ($this->websitePath != $this->CaMykSPath and file_exists($this->websitePath.'./Assets/Libraries')) {
            foreach (glob($this->websitePath.'./Assets/Libraries/*'.CAMYKS_LIBRARYEXTENSION) as $file)
                require_once($file);
        }

        /* Clean captured extra code in live mode */
        if ($this->get_configValue('Website_Status') == false)
            ob_clean();
    }

    /* Mark: Initialisation sub methods */

    /**
     * Define encoding.
     * @return void
     */
    private function define_encoding(): void {
        if (extension_loaded('mbstring'))
            mb_internal_encoding($this->get_configValue('Website_Encoding', 'UTF8'));
    }

    /**
     * Check server requirements.
     * @return void
     */
    private function check_serverRequirements(): void {
        /* Check PHP version */
        if (version_compare(PHP_VERSION, CAMYKS_PHPMINVERSION, '<')) {
            $this->trigger_error('CaMykS', 1, 'Current PHP version ('.PHP_VERSION.') doesn\'t meet minimum requirements.'."\n".
            'To run CaMykS2 properly, PHP engine must be, at least, version '.$this->PHPMinVersion.".\n".
            'Please update your version of PHP, before running CaMykS2.',
            '', null, null, true);
        }

        /* Check mod_rewrite module */
        if (PHP_SAPI !== 'cli' && !server_checkModuleAvailability('mod_rewrite')) {
            $this->trigger_error('CaMykS', 2, 'URL rewriting module must be enabled.'."\n".
            'Please turn on the URL rewriting module of your web software, before running CaMykS2.',
            '', null, null, true);
        }
    }

    /* Mark: Plugin related methods */

    /**
     * Return plugin type list.
     * @return array
     */
    public function get_pluginTypes(): array {
        return array('Component', 'Module', 'Template', 'Theme');
    }

    /**
     * Load plugin from its source.
     * @param string $name
     * @param string $type
     * @param string $location
     * @return Plugin|false
     */
    public function &load_plugin(string $name, string $type, ?string $location=null): Plugin|false {
        /* Check for Location:Plugin format */
        if (str_contains($name, ':')) {
            $parts = explode(':', $name, 2);
            $location = $location ?? $parts[0];
            $name = $parts[1];
        }

        /* Define plugins folder */
        $folder = strtolower($type) === 'utility' ? 'Utilities' : ucwords(strtolower($type)).'s';

        /* Build full class name */
        $class = 'CaMykS2\\Plugins\\'.$folder.'\\'.$name.'\\'.$name;

        /* Check class is already loaded */
        if (!class_exists($class)) {
            /* Check is in system plugins */
            if ($location == 'System' or ($location === null and $this->check_engineFileExists('Core/Plugins/'.$folder.'/'.$name.'/'.$name.CAMYKS_LIBRARYEXTENSION))) {
                $location = 'System';
                $path = $this->get_engineFileFullPath('Core/Plugins/'.$folder.'/'.$name);
            }

            /* Check is in shared plugins */
            elseif ($location == 'Shared' or ($location === null and $this->check_engineFileExists('Plugins/'.$folder.'/'.$name.'/'.$name.CAMYKS_LIBRARYEXTENSION))) {
                $location = 'Shared';
                $path = $this->get_engineFileFullPath('Plugins/'.$folder.'/'.$name);
            }

            /* Check is in website plugins */
            elseif ($location == 'Website' or ($location === null and  $this->check_websiteFileExists('Plugins/'.$folder.'/'.$name.'/'.$name.CAMYKS_LIBRARYEXTENSION))) {
                $location = 'Website';
                $path = $this->get_websiteFileFullPath('Plugins/'.$folder.'/'.$name);
            }

            /* Plugin not found */
            else {
                /* Log error ? */

                /* Return failure */
                return $this->falseRef;
            }

            /* Load plugin file */
            require_once $path.'/'.$name.CAMYKS_LIBRARYEXTENSION;

            /* Check if class exists */
            if (!class_exists($class))
                return $this->falseRef;
        }

        /* Load plugin object */
        try {
            $plugin = new $class($location);
            return $plugin;

        } catch (Exception $e) {
            /* Log error */

            /* Return failure */
            return $this->falseRef;
        }
    }

    /**
     * Load component.
     * @param string $name
     * @param string $location
     * @return Component|false
     */
    public function load_component(string $name, ?string $location=null): Component|false {
        return $this->load_plugin($name, 'Component', $location);
    }

    /**
     * Load module.
     * @param string $name
     * @param string $location
     * @return Module|false
     */
    public function load_module(string $name, ?string $location=null): Module|false {
        return $this->load_plugin($name, 'Module', $location);
    }

    /**
     * Load template.
     * @param string $name
     * @param string $location
     * @return Template|false
     */
    public function load_template(string $name, ?string $location=null): Template|false {
        return $this->load_plugin($name, 'Template', $location);
    }

    /**
     * Load theme.
     * @param string $name
     * @param string $location
     * @return Theme|false
     */
    public function load_theme(string $name, ?string $location=null): Theme|false {
        return $this->load_plugin($name, 'Theme', $location);
    }

    /**
     * Load utility.
     * @param string $name
     * @param string $location
     * @return Plugin|false
     */
    public function load_utility(string $name, ?string $location=null): Plugin|false {
        return $this->load_plugin($name, 'Utility', $location);
    }

    /**
     * Return link to stored plugin object.
     * @param string $name
     * @param string $type
     * @param boolean $autoLoad
     * @param string $location
     * @return Plugin|false
     */
    public function &get_plugin(string $name, string $type, bool $autoLoad=false, ?string $location=null): Plugin|false {
        /* Check for Location:Plugin format */
        if (str_contains($name, ':')) {
            $parts = explode(':', $name, 2);
            $location = $location ?? $parts[0];
            $name = $parts[1];
        }

        /* Define plugins folder */
        $folder = strtolower($type) === 'utility' ? 'Utilities' : ucwords(strtolower($type)).'s';

        /* Check is in loaded plugin */
        if (isset($this->plugins[$folder][$name]))
            return $this->plugins[$folder][$name];

        /* Try to load plugin */
        if ($autoLoad and ($plugin = $this->load_plugin($name, $type, $location)) !== false) {
            /* Store plugin */
            $this->plugins[$folder][$name] = &$plugin;

            /* Return plugin */
            return $this->plugins[$folder][$name];
        }

        /* Return failure */
        return $this->falseRef;
    }

    /**
     * Return link to component object.
     * @param string $name
     * @param boolean $autoLoad
     * @param string $location
     * @return Component|false
     */
    public function &get_component(string $name, bool $autoLoad=false, ?string $location=null): Component|false {
        return $this->get_plugin($name, 'Component', $autoLoad, $location);
    }

    /**
     * Return link to module object.
     * @param string $name
     * @param boolean $autoLoad
     * @param string $location
     * @return Module|false
     */
    public function &get_module(string $name, bool $autoLoad=false, ?string $location=null): Module|false {
        return $this->get_plugin($name, 'Module', $autoLoad, $location);
    }

    /**
     * Return link to theme object.
     * @param string $name
     * @param boolean $autoLoad
     * @param string $location
     * @return Theme|false
     */
    public function &get_theme(string $name, bool $autoLoad=false, ?string $location=null): Theme|false {
        return $this->get_plugin($name, 'Theme', $autoLoad, $location);
    }

    /**
     * Return link to template object.
     * @param string $name
     * @param boolean $autoLoad
     * @param string $location
     * @return Template|false
     */
    public function &get_template(string $name, bool $autoLoad=false, ?string $location=null): Template|false {
        return $this->get_plugin($name, 'Template', $autoLoad, $location);
    }

    /**
     * Return link to utility object.
     * @param string $name
     * @param boolean $autoLoad
     * @param string $location
     * @return Plugin|false
     */
    public function &get_utility(string $name, bool $autoLoad=false, ?string $location=null): Plugin|false {
        return $this->get_plugin($name, 'Utility', $autoLoad, $location);
    }

    /**
     * Return available component list.
     * @param array $params
     * @return array
     */
    public function get_availableComponents(array $params=array()): array {
        /* Build default params */
        $defaultParams = array('Type'=>null);

        /* Merge params */
        $params = array_merge($defaultParams, $params);

        /* Load available components */
        $components = $this->get_availablePlugins(array_merge($params, array('PluginType'=>'Component')));

        /* Filter by component type if requested */
        if (!is_null($params['Type']) and $params['Type'] !== '') {
            $filteredComponents = array();
            foreach ($components as $name => $component) {
                if ($component->get_componentType() === $params['Type'])
                    $filteredComponents[$name] = $component;
            }
            return $filteredComponents;
        }

        /* Return components */
        return $components;
    }

    /**
     * Return enabled component list, optionally filtered by component type.
     * @param string|null $componentType
     * @return array
     */
    public function get_enabledComponents(?string $componentType=null): array {
        /* Initialise component list */
        $components = array();

        /* Retrieve enabled components via SystemPluginManager if database connection is active */
        $pluginManager = $this->get_module('SystemPluginManager');
        if ($pluginManager !== false and !is_null($this->databaseConnection)) {
            $enabledPlugins = $pluginManager->get_enabledPluginList('Component');
            foreach ($enabledPlugins as $pluginInfo) {
                $component = $this->get_plugin($pluginInfo->Name, 'Component', true, $pluginInfo->Location);
                if ($component !== false)
                    $components[$pluginInfo->Name] = $component;
            }
        } else {
            /* Fallback to currently loaded components */
            $components = $this->plugins['Components'];
        }

        /* Filter by component type if requested */
        if (!is_null($componentType) and $componentType !== '') {
            $filteredComponents = array();
            foreach ($components as $name => $component) {
                if ($component->get_componentType() === $componentType)
                    $filteredComponents[$name] = $component;
            }
            return $filteredComponents;
        }

        /* Return enabled components */
        return $components;
    }

    /**
     * Return enabled module list, optionally filtered by module sub-type.
     * @param string|null $moduleSubType
     * @return array
     */
    public function get_enabledModules(?string $moduleSubType=null): array {
        /* Initialise module list */
        $modules = array();

        /* Retrieve enabled modules via SystemPluginManager if database connection is active */
        $pluginManager = $this->get_module('SystemPluginManager');
        if ($pluginManager !== false and !is_null($this->databaseConnection)) {
            $enabledPlugins = $pluginManager->get_enabledPluginList('Module');
            foreach ($enabledPlugins as $pluginInfo) {
                $module = $this->get_plugin($pluginInfo->Name, 'Module', true, $pluginInfo->Location);
                if ($module !== false)
                    $modules[$pluginInfo->Name] = $module;
            }
        } else {
            /* Fallback to currently loaded modules */
            $modules = $this->plugins['Modules'];
        }

        /* Filter by module sub-type if requested */
        if (!is_null($moduleSubType) and $moduleSubType !== '') {
            $filteredModules = array();
            foreach ($modules as $name => $module) {
                if (method_exists($module, 'get_moduleType') and $module->get_moduleType() === $moduleSubType) {
                    $filteredModules[$name] = $module;
                } elseif (isset($module->moduleType) and $module->moduleType === $moduleSubType) {
                    $filteredModules[$name] = $module;
                }
            }
            return $filteredModules;
        }

        /* Return enabled modules */
        return $modules;
    }

    /**
     * Return available module title list.
     * @param array $params
     * @return array
     */
    public function get_availableModules(array $params=array()): array {
        /* Build default params */
        $defaultParams = array('Type'=>null);

        /* Merge params */
        $params = array_merge($defaultParams, $params);

        /* Load all available modules */
        $modules = $this->get_availablePlugins(array_merge($params, array('PluginType'=>'Module')));

        /* Filter by module type if requested */
        if (!is_null($params['Type']) and $params['Type'] !== '') {
            $filteredModules = array();
            foreach ($modules as $name => $module) {
                if (method_exists($module, 'get_moduleType') and $module->get_moduleType() === $params['Type']) {
                    $filteredModules[$name] = $module;
                } elseif (isset($module->moduleType) and $module->moduleType === $params['Type']) {
                    $filteredModules[$name] = $module;
                }
            }
            return $filteredModules;
        }

        /* Return module list */
        return $modules;
    }

    /**
     * Return available theme title list.
     * @param array $params
     * @return array
     */
    public function get_availableThemes(array $params=array()): array {
        /* Return plugins */
        return $this->get_availablePlugins(array_merge($params, array('PluginType'=>'Theme')));
    }

    /**
     * Return available template title list.
     * @param array $params
     * @return array
     */
    public function get_availableTemplates(array $params=array()): array {
        /* Return plugins */
        return $this->get_availablePlugins(array_merge($params, array('PluginType'=>'Template')));
    }

    /**
     * Return available plugin title list.
     * @param array $params
     * @return array
     */
    private function get_availablePlugins(array $params): array {
        /* Build default params */
        $defaultParams = array('Location'=>array('Website', 'Shared', 'System'), 'Package'=>null, 'PluginType'=>null, 'PluginSubType'=>'', 'AddFolder'=>false);

        /* Merge params */
        $params = array_merge($defaultParams, $params);

        /* Check params */
        if (is_string($params['Location']))
            $params['Location'] = array($params['Location']);

        /* Initialise list */
        $plugins = array();

        /* Check plugin type */
        if ($params['PluginSubType'] !== '')
            $params['PluginSubType'] = '/'.$params['PluginSubType'];

        /* Build folders following locations */
        $folders = array();
        if (in_array('System', $params['Location']))
            $folders['System'] = $this->get_engineFileFullPath('Core/Plugins/'.$params['PluginType'].'s'.$params['PluginSubType']);
        if (in_array('Shared', $params['Location']))
            $folders['Shared'] = $this->get_engineFileFullPath('Plugins/'.$params['PluginType'].'s'.$params['PluginSubType']);
        if (in_array('Website', $params['Location']))
            $folders['Website'] = $this->get_websiteFileFullPath('Plugins/'.$params['PluginType'].'s'.$params['PluginSubType']);

        /* Load plugins from each folders */
        foreach ($folders as $location => $folder) {
            $pluginNames = folder_listFolders($folder);

            foreach ($pluginNames as $pluginName) {
                $plugin = $this->load_plugin($pluginName, $params['PluginType'], $location);
                if ($plugin === false)
                    continue;
                if (!is_null($params['Package']) and $plugin->get_package() !== $params['Package'])
                    continue;
                $plugins[($params['AddFolder'] ? $location.':' : '').$pluginName] = $plugin;
            }
        }

        /* Return plugin list */
        return $plugins;
    }

    /**
     * Return system required plugins.
     * @return array
     */
    public function get_systemPlugins(): array {
        return $this->systemPlugins;
    }

    /**
     * Load system required plugins.
     * @return void
     * @todo
     */
    private function load_systemPlugins(): void {
        foreach ($this->systemPlugins as $pluginData) {
            $instance = $this->get_plugin($pluginData['Name'], $pluginData['Type'], true, $pluginData['Location']);

            /* Check plugin loading */
            if ($instance === false) {
                /* Throw fatal error */
                $this->trigger_error('CaMykS', 101, 'CaMykS can\'t load system required plugin '.$pluginData['Name'].'.', '', __FILE__, __LINE__-3, true);
            }

            /* Check plugin is installed */
        }
    }

    /**
     * Load website plugins.
     * @return void
     */
    private function load_websitePlugins(): void {
        /* Load plugin manager */
        $pluginManager = $this->get_module('SystemPluginManager', true);

        /* Load enabled plugins list from plugin manager */
        $enabledPlugins = $pluginManager->get_enabledPluginList();

        /* Load plugins */
        foreach ($enabledPlugins as $plugin) {
            $instance = $this->get_plugin($plugin->Name, $plugin->Type, true, $plugin->Location);
            if ($instance === false) {
                /* Plugin loading failed, log error */
                $this->trigger_error('CaMykS', 102, 'CaMykS can\'t load enabled plugin '.$plugin->Name.'.', '', __FILE__, __LINE__-2);
            } else {
                /* Store installed version in plugin instance */
                $instance->set_installedVersion($plugin->Version);

                /* Initialise plugin */
                $instance->initialise();
            }
        }
    }

    /**
     * Check loaded plugins for updates.
     * @return void
     */
    private function check_pluginUpdates(): void {
        /* Load plugin manager */
        $pluginManager = $this->get_module('SystemPluginManager');
        if ($pluginManager === false)
            return;

        /* Iterate through all loaded plugins */
        foreach ($this->plugins as $pluginFolder => $plugins) {
            foreach ($plugins as $name => $plugin) {
                /* Skip if plugin is not properly loaded */
                if (!is_object($plugin))
                    continue;

                /* Get current installed version */
                $installedVersion = $plugin->get_installedVersion();
                if ($installedVersion === '')
                    continue;

                /* Compare version with source version */
                if (version_compare($plugin->get_version(), $installedVersion, '>')) {
                    /* Execute plugin update */
                    if ($plugin->update($installedVersion)) {
                        /* Update version in database */
                        $pluginManager->update_pluginVersion($plugin->get_name(), $plugin->get_version());

                        /* Update installed version in plugin object */
                        $plugin->set_installedVersion($plugin->get_version());
                    } else {
                        /* Log error */
                        $this->trigger_error('CaMykS', 103, 'Failed to update plugin '.$plugin->get_name().' from '.$installedVersion.' to '.$plugin->get_version().'.', '', __FILE__, __LINE__-8);
                    }
                }
            }
        }
    }

    /* Mark: File related methods */

    /**
     * Check if given engine file exists.
     * @param string $filePath
     * @return boolean result
     */
    public function check_engineFileExists(string $filePath): bool {
        return file_exists($this->get_engineFileFullPath($filePath));
    }

    /**
     * Return engine file full path.
     * @param string $filePath
     * @return string
     */
    public function get_engineFileFullPath(string $filePath): string {
        $path = $this->CaMykSPath . ($filePath !== '' ? '/'.$filePath : '');
        $real = realpath($path);
        return $real !== false ? $real : file_getVirtualRealPath($path);
    }

    /**
     * Check if given website file exists.
     * @param string $filePath
     * @return boolean result
     */
    public function check_websiteFileExists(string $filePath): bool {
        return file_exists($this->get_websiteFileFullPath($filePath));
    }

    /**
     * Return website file full path.
     * @param string $filePath
     * @return string
     */
    public function get_websiteFileFullPath(string $filePath): string {
        $path = $this->websitePath . ($filePath !== '' ? '/'.$filePath : '');
        $real = realpath($path);
        return $real !== false ? $real : file_getVirtualRealPath($path);
    }

    /**
     * Return website data file full path.
     * @param string $filePath
     * @return string
     */
    public function get_websiteDataFileFullPath(string $filePath): string {
        $path = $this->websitePath . '/Data' . ($filePath !== '' ? '/'.$filePath : '');
        $real = realpath($path);
        return $real !== false ? $real : file_getVirtualRealPath($path);
    }

    /**
     * Create website data file full path.
     * @param string $filePath
     * @return boolean success
     */
    public function create_websiteDataFileFullPath(string $filePath): bool {
        return folder_completePath($this->websitePath.'/Data/'.$filePath);
    }

    /**
     * Check if given path is autorised to be read or written.
     * @param string $path
     * @param string $action
     * @return boolean result
     */
    public function check_pathAccessibility(string $path, string $action='Read'): bool {
        /* Check action */
        if (!in_array($action, array('Read', 'Write', 'Delete')))
            return false;

        /* Load folders */
        if (is_null($this->accessibilityFolders))
            $this->load_accessibilityFolders();

        /* Check acessiblity */
        foreach ($this->accessibilityFolders as $folder => $permissions) {
            /* Check permission is available */
            if (!in_array($action, $permissions))
                continue;

            /* Check is in path */
            if (file_checkIsInPath($path, $folder))
                return true;
        }

        /* Return default value */
        return false;
    }

    /**
     * Load accessibility folders.
     * @return void
     */
    private function load_accessibilityFolders(): void {
        /* Build folder */
        $this->accessibilityFolders = array(
            /* Read permission on website root */
            $this->get_websiteFileFullPath('') => array('Read'),

            /* Read/write permission on website configuration */
            $this->get_websiteFileFullPath('Configuration') => array('Read', 'Write'),

            /* Read/write permission on website data */
            $this->get_websiteFileFullPath('Data') => array('Read', 'Write', 'Delete'),

            /* Read permission on CaMykS root */
            $this->get_engineFileFullPath('') => array('Read'),

            /* Read/write permission on tmp folder */
            folder_getTemporaryFolder() => array('Read', 'Write', 'Delete'),
        );
    }

    /**
     * Adds manager folders to accessibility folders.
     * @return void
     */
    private function add_managerAccessibilityFolders(): void {
        /* Load folders */
        if (is_null($this->accessibilityFolders))
            $this->load_accessibilityFolders();

        /* Read/write permission on CaMykS configuration in manager mode */
        if ($this->mode === CAMYKS_MODE_MANAGER) {
            $this->accessibilityFolders[$this->get_engineFileFullPath('Core/Configuration')] = array('Read', 'Write');
            $this->accessibilityFolders[realpath($this->get_configValue('Manager_SiteListPath'))] = array('Read', 'Write');
        }
    }

    /* Mark: URL related methods */

    /**
     * Define website required URL.
     * @param string $SSLMode
     * @return void
     */
    private function define_baseURL(?string $SSLMode='Default'): void {
        if (is_null($SSLMode))
            $SSLMode = 'Default';
        $this->websiteURL = url_getURLWithSSLMode($SSLMode, $this->get_configValue('Website_URL'));
    }

    /**
     * Return website path.
     * @return string
     */
    public function get_websitePath(): string {
        return isset($this->websitePath) ? $this->websitePath : getcwd();
    }

    /**
     * Return site path.
     * @return string
     */
    public function get_sitePath(): string {
        return $this->get_websitePath();
    }

    /**
     * Return website URL.
     * @return string
     */
    public function get_websiteURL(): string {
        return isset($this->websiteURL) ? $this->websiteURL : '';
    }

    /**
     * Return site URL.
     * @return string
     */
    public function get_siteURL(): string {
        return $this->get_websiteURL();
    }

    /**
     * Return base URL, case of given mode.
     * @param string $URLMode
     * @return string
     */
    public function get_baseURL(?string $URLMode=null): string {
        /* Check for website default URL mode */
        if ($URLMode == null)
            $URLMode = $this->get_configValue('Visit_URLMode');
        if ($URLMode == null)
            $URLMode = 'Relative';

        /* Return base url from mode */
        return url_getBaseURLFromMode($URLMode, $this->websiteURL);
    }

    /**
     * Return HTML admin mode link.
     * @param string|null $module
     * @param array $params
     * @param string|null $URLMode
     * @return string
     */
    public function get_adminLink(?string $module=null, array $params=array(), ?string $URLMode=null): string {
        $entryPoint = $this->get_configValue('Admin_EntryPoint', 'admin.php');
        $link = $this->get_baseURL($URLMode) . $entryPoint;

        $queryParams = array();
        if (!empty($module)) {
            $queryParams['module'] = $module;
        }
        foreach ($params as $key => $value) {
            if ($key !== '') {
                $queryParams[$key] = $value;
            }
        }

        if (!empty($queryParams)) {
            $link .= '?' . http_build_query($queryParams);
        }

        return $link;
    }

    /**
     * Return website file URL.
     * @param string $filePath
     * @param string $URLMode
     * @return string
     */
    public function get_websiteFileURL(string $filePath, ?string $URLMode=null): string {
        return $this->get_baseURL($URLMode).$filePath;
    }

    /* Mark: Plugin related files */

    /**
     * Return website plugin file URL.
     * @param string $filePath
     * @param string $URLMode
     * @return string
     */
    public function get_websitePluginFileURL(string $filePath, ?string $URLMode=null): string {
        return $this->get_baseURL($URLMode).($this->websitePluginLink != '' ? $this->websitePluginLink.'/' : '').$filePath;
    }

    /**
     * Return shared plugin file URL.
     * @param string $filePath
     * @param string $URLMode
     * @return string
     */
    public function get_sharedPluginFileURL(string $filePath, ?string $URLMode=null): string {
        return $this->get_baseURL($URLMode).($this->sharedPluginLink != '' ? $this->sharedPluginLink.'/' : '').$filePath;
    }

    /**
     * Return core plugin file URL.
     * @param string $filePath
     * @param string $URLMode
     * @return string
     */
    public function get_corePluginFileURL(string $filePath, ?string $URLMode=null): string {
        return $this->get_baseURL($URLMode).($this->corePluginLink != '' ? $this->corePluginLink.'/' : '').$filePath;
    }

    /* Mark: Assets related files */

    /**
     * Return asset file path.
     * @param string $asset
     * @return string
     */
    public function get_assetFilePath(string $asset): string {
        /* Check for asset with identifier */
        $fileName = explode('?', $asset);
        $asset = $fileName[0];

        /* Check file in website */
        $file = 'Assets/'.$asset;
        if ($this->mode < 3) {
            if (file_exists($file))
                return $file;
        }

        /* Check file in CaMykS */
        $file = 'Core/'.$file;
        if ($this->check_engineFileExists($file))
            return $this->get_engineFileFullPath($file);

        /* Default for file that doesn't exist */
        return '';
    }

    /**
     * Return asset file URL.
     * @param string $asset
     * @param string $URLMode
     * @return string
     */
    public function get_assetFileURL(string $asset, ?string $URLMode=null): string {
        /* Check for asset with identifier */
        $fileName = explode('?', $asset);
        $asset = $fileName[0];
        $identifier = isset($fileName[1]) ? '?'.$fileName[1] : '';

        /* Check file in website */
        if ($this->mode < 3) {
            if (file_exists('Assets/'.$asset))
                return $this->get_baseURL($URLMode).'Assets/'.$asset.$identifier;
        }

        /* Check file in CaMykS */
        if ($this->check_engineFileExists('Core/Assets/'.$asset))
            return $this->get_baseURL($URLMode).($this->coreAssetLink != '' ? $this->coreAssetLink.'/' : '').$asset.$identifier;

        /* Default for files that don't exists */
        return '';
    }

    /**
     * Load asset layout.
     * @param string $layout
     * @param mixed $context
     * @return string
     */
    public function load_assetLayout(string $layout, mixed $context=null): string {
        /* Save context */
        $this->layoutContext = $context;

        /* Check file in website */
        $file = 'Assets/Layouts/'.$layout.CAMYKS_LAYOUTEXTENSION;
        if ($this->mode < 3) {
            if (file_exists($file))
                include $file;
        }

        /* Check file in CaMykS */
        $file = 'Core/'.$file;
        if ($this->check_engineFileExists($file))
            include $file;

        /* Default for files that don't exists */
        return '';
    }

    /**
     * Return asset data.
     * @param string $data
     * @return mixed
     */
    public function get_assetData(string $data): mixed {
        /* Load data if not present */
        if (!isset($this->assetData[$data])) {
            $dataFile = new File($this->get_assetFilePath('Data/'.$data.CAMYKS_ASSETDATAEXTENSION));
            $assetData = $dataFile->get_JSONData();
            if (is_null($assetData))
                return array();
            $this->assetData[$data] = $assetData;
        }

        /* Return data */
        return $this->assetData[$data];
    }

    /**
     * Unload asset data.
     * @param string $data
     * @return void
     */
    public function unload_assetData(string $data): void {
        if (isset($this->assetData[$data]))
            unset($this->assetData[$data]);
    }

    /* Mark: Scripts assets related methods */

    /**
     * Load engine script.
     * @param string $file
     * @param string $folder
     * @param array $params
     * @param string $URLMode
     * @return void
     */
    public function load_engineJSScript(string $file, string $folder, array $params=array(), ?string $URLMode=null): void {
        /* Default params */
        $defaultParams = array('async'=>'');
        $params = array_merge($defaultParams, $params);

        /* Attach script to HTML Page */
        if (isset($this->HTMLPage))
            $this->HTMLPage->add_JSFile($this->get_assetFileURL('Scripts/'.$folder.'/'.$file, $URLMode), $params);
    }

    /**
     * Load CaMykS client-side object.
     * @return void
     */
    public function load_CaMykSJSScript(): void {
        /* Load object script */
        $this->load_engineJSScript('CaMykS.js?v=1.0pre2', 'Objects');

        /* Add object initialisation */
        if (isset($this->HTMLPage))
            $this->HTMLPage->add_JSScript('CaMykS.initialise();', true, 'load');
    }

    /* Mark: Language related methods */

    /**
     * Load current language from context.
     * @param integer $mode
     * @return void
     */
    private function load_currentLanguage(?int $mode=null): void {
        /* Check mode */
        if (is_null($mode)) $language = $this->get_currentLanguage();

        /* Load language from request */

        /* Load language from current session and given mode */

        /* Load language from user agent */

        /* Define language to website default language */

        /* Define language to CaMykS default language */
        $language = CAMYKS_DEFAULTLANGUAGE;

        /* Apply language */
        $this->set_currentLanguage($language);
    }

    /**
     * Set current language.
     * @param string $language
     * @return boolean success
     */
    public function set_currentLanguage(string|Language $language): bool {
        /* Read language */
        if ($language instanceof Language) {
            $this->currentLanguage = $language;
        } else {
            $this->currentLanguage = new Language($language);
        }

        /* Change system language */
        if (setlocale(LC_ALL, language_getSystemLanguages($this->currentLanguage->get_value())) === false)
            return false;

        /* Return success */
        return true;
    }

    /**
     * Return current language.
     * @return string
     */
    public function get_currentLanguage(): Language {
        if (is_null($this->currentLanguage))
            $this->currentLanguage = new Language('fr_FR');
        return $this->currentLanguage;
    }

    /**
     * Return current language value.
     * @return string
     */
    public function get_currentLanguageValue(): string {
        return $this->currentLanguage->get_value();
    }

    /**
     * Return list of site languages.
     * @return array
     */
    public function get_siteLanguages(): array {
        $languages = $this->get_configValue('Admin_EditionLanguages', array($this->get_currentLanguageValue()));
        return is_array($languages) ? $languages : array($this->get_currentLanguageValue());
    }

    /* Mark: Locale related methods */

    /**
     * Load locale file.
     * @param string $file
     * @param string $prefix
     * @param string $language
     * @return boolean success
     */
    public function load_locales(string $file, string $prefix='', ?string $language=null): bool {
        /* Check language */
        if (is_null($language))
            $language = $this->get_currentLanguage();

        /* Load language sequence */
        $languages = language_getLocaleLoadingSequence($language);

        /* Try language sequence */
        foreach ($languages as $l) {
            /* Check locale is already loaded and still active */
            if (isset($this->loadedLocales[$file]) and $this->loadedLocales[$file] == $l)
                return true;

            /* Try to load locale file */
            if ($this->load_localeFile($file, $prefix, $l))
                return true;
        }

        /* No locale found for given language, try to load default language locales */
        $languages = language_getLocaleLoadingSequence(CAMYKS_DEFAULTLANGUAGE);

        /* Try language sequence */
        foreach ($languages as $l) {
            /* Check locale is already loaded and still active */
            if (isset($this->loadedLocales[$file]) and $this->loadedLocales[$file] == $l)
                return true;

            /* Try to load locale file */
            if ($this->load_localeFile($file, $prefix, $l))
                return true;
        }

        /* No locale file found, return failure */
        return false;
    }

    /**
     * Load engine locale file.
     * @param string $file
     * @param string $prefix
     * @param string $language
     * @return boolean success
     */
    public function load_engineLocales(string $file, string $prefix='', ?string $language=null): bool {
        if (file_exists($this->get_engineFileFullPath('/Core/Locales/'.$file)))
            return $this->load_locales($this->get_engineFileFullPath('/Core/Locales/'.$file), $prefix, $language);
        return false;
    }

    /**
     * Check if locale exists.
     * @param string $key
     * @param string $prefix
     * @return boolean result
     */
    public function check_locale(string $key, string $prefix=''): bool {
        /* Do the check, with prefix */
        if ($prefix != '' and isset($this->locales[$prefix.'_'.$key]))
            return true;

        /* Do the check, without prefix */
        return isset($this->locales[$key]);
    }

    /**
     * Return locale string.
     * @param string $key
     * @param string $prefix
     * @param mixed $data
     * @param string $default
     * @return string
     */
    public function get_locale(string $key, string $prefix='', mixed $data=array(), ?string $default=null): string {
        /* Check data value */
        if (is_null($data))
            $data = array();
        if (!is_array($data))
            $data = array($data);

        /* Search and return locale from key with prefix */
        if ($prefix != '' and isset($this->locales[$prefix.'_'.$key]))
            return vsprintf($this->locales[$prefix.'_'.$key], $data);

        /* Search and return locale from key without prefix */
        if (isset($this->locales[$key]))
            return vsprintf($this->locales[$key], $data);

        /* Key not found, return default value */
        if (!is_null($default))
            return vsprintf($default, $data);

        /* No default values, return key */
        return $key;
    }

    /**
     * Return keys from locale.
     * @param string $value
     * @param string $prefix
     * @return array
     */
    public function get_localeKeysByValue(string $value, string $prefix=''): array {
        /* Search keys */
        $keys = array_keys($this->locales, $value);

        /* Remove prefix, if given */
        if ($prefix != '')
            $keys = preg_filter('/^'.preg_quote($prefix).'_(.*)/', '$1', $keys);

        /* Return keys */
        return $keys;
    }

    /**
     * Load locale file.
     * @param string $file
     * @param string $prefix
     * @param string $language
     * @return boolean success
     */
    private function load_localeFile(string $file, string $prefix, string $language): bool {
        /* Build path */
        $path = $file .'/Locales.'.$language.CAMYKS_LIBRARYEXTENSION;

        /* Check if file exists */
        if (!file_exists($path))
            return false;

        /* Update locale files list */
        $this->loadedLocales[$file] = $language;

        /* Load file */
        require $path;

        /* Check locales variables */
        if (!isset($locales) or !is_array($locales))
            return false;

        /* Update locales with prefix */
        if (trim($prefix) != '')
            $locales = array_prefixKeys($locales, trim($prefix).'_');

        /* Add locales to existing locales list */
        $this->locales = array_merge($this->locales, $locales);

        /* Return success */
        return true;
    }

    /**
     * Return available locale languages for plugin.
     * @param string $folder
     * @return array
     */
    public function get_availableEngineLocaleLanguages(string $folder=''): array {
        /* Load file list */
        $files = glob($this->CaMykSPath.'/Core/Locales'.($folder != ''? '/'.$folder : '').'/*');

        /* Initialise result list */
        $result = array();

        /* Add languages to list */
        foreach ($files as $file) {
            $file = basename($file);
            if (preg_match('/Locales.(.*).php.inc/', $file, $match))
                $result[] = $match[1];
        }

        /* Return result */
        return $result;
    }

    /** Logging & errors related methods */

    /**
     * Trigger an internal error.
     * @param string $origin
     * @param integer $code
     * @param string $message
     * @param string $details
     * @param string $file
     * @param integer $line
     * @param boolean $isFatal
     * @return void
     */
    public function trigger_error(string $origin, int $code, string $message, string $details, string $file='', int $line=0, bool $isFatal=false): void {
        if (!is_null($this->errorHandler) && $this->errorHandler !== false)
            $this->errorHandler->handle_CaMykSError($origin, $code, $message, $details, $file, $line, $isFatal);
    }

    /**
     * Trigger an database error.
     * @param integer $code
     * @param string $origin
     * @param integer $code
     * @param string $message
     * @param string $details
     * @param string $file
     * @param integer $line
     * @return void
     */
    public function trigger_databaseError(string $origin, int $code, string $message, string $details='', string $file='', int $line=0): void {
        if (!is_null($this->errorHandler) && $this->errorHandler !== false)
            $this->errorHandler->handle_CaMykSDatabaseError($code, $message, $details, $file, $line);
    }

    /**
     * Log a message.
     * @param string $object
     * @param string $action
     * @param string $message
     * @param mixed $level
     * @return boolean success
     */
    public function log_message(string $object, string $action, string $message='', mixed $level=null): bool {
        $logManager = $this->get_module('SystemLogManager', true);
        if ($logManager === false)
            return false;
        return $logManager->log_message($object, $action, $message, $level);
    }

    /**
     * Log messages.
     * @param string $object
     * @param array $messages
     * @param mixed $level
     * @return boolean success
     */
    public function log_messages(string $object, array $messages=array(), mixed $level=null): bool {
        $logManager = $this->get_module('SystemLogManager', true);
        if ($logManager === false)
            return false;
        return $logManager->log_messages($object, $messages, $level);
    }

    /**
     * Log an error.
     * @param CaMykS2\Error $error
     * @return boolean success
     */
    public function log_error(Error $error): bool {
        $logManager = $this->get_module('SystemLogManager', true);
        if ($logManager === false)
            return false;
        return $logManager->log_error($error);
    }

    /**
     * Display splash message.
     * @param string $layout
     * @param string $content
     * @param integer $HTTPCode
     * @return void
     */
    public function display_splashMessage(string $layout, string $content='', int $HTTPCode=200): void {
        /* Send HTTP code */
        $this->HTMLPage->set_status($HTTPCode);

        /* Display page headers */
        $this->HTMLPage->add_styleIncludedFile($this->get_assetFilePath('Styles/Page.css'));
        $this->HTMLPage->write_header();

        /* Display page header */
        $this->load_assetLayout('Page/Header');

        /* Display error */
        $this->load_assetLayout($layout, $content);

        /* Display page footer */
        $this->load_assetLayout('Page/Footer');

        /* Close CaMykS */
        $this->close();
    }

    /* Mark: Events handler related methods */

    /**
     * Register an event handler.
     * @param string $event
     * @param Object $plugin
     * @return void
     */
    public function register_eventHandler(string $event, CaMykS2\Plugin &$plugin): void {
        $this->eventsHandlers[$event][] = $plugin;
    }

    /**
     * Run event handlers.
     * @param string $event
     * @return void
     */
    private function run_eventHandlers(string $event): void {
        foreach ($this->eventsHandlers[$event] as $plugin) {
            switch ($event) {
                case 'onInitialise' :       $plugin->execute_onCaMykSInitialise(); break;
                case 'onVisitPageLoad' :    $plugin->execute_onCaMykSVisitPageLoad(); break;
                case 'onVisitBodyOpen' :    $this->HTMLPage->write_HTMLContent($plugin->execute_onCaMykSVisitBodyOpen()); break;
                case 'onVisitBodyClose' :   $this->HTMLPage->write_HTMLContent($plugin->execute_onCaMykSVisitBodyClose()); break;
                case 'onAdminPageLoad' :    $plugin->execute_onCaMykSAdminPageLoad(); break;
                case 'onAdminBodyOpen' :    $this->HTMLPage->write_HTMLContent($plugin->execute_onCaMykSAdminBodyOpen()); break;
                case 'onAdminBodyClose' :   $this->HTMLPage->write_HTMLContent($plugin->execute_onCaMykSAdminBodyClose()); break;
                case 'onTerminate' :        $plugin->execute_onCaMykSTerminate(); break;
            }
        }
    }

    /* Mark: Database related methods */

    /**
     * Register a database connection.
     * @param Object $connection
     * @return void
     */
    public function register_databaseConnection(DatabaseConnector $connection): void {
        $this->openedDBConnections[$connection->get_connectionName()] = &$connection;
    }

    /**
     * Close a database connection.
     * @param string $connectionName
     * @return boolean success
     */
    public function close_databaseConnection(string $connectionName='Main'): bool {
        /* Check connection */
        if (!isset($this->openedDBConnections[$connectionName]))
            return false;

        /* Close connection */
        if (!$this->openedDBConnections[$connectionName]->close_connection())
            return false;

        /* Unregister connection */
        unset($this->openedDBConnections[$connectionName]);
        return true;
    }

    /**
     * Close all database connection.
     * @return void
     */
    public function close_databaseConnections(): void {
        foreach ($this->openedDBConnections as $connection)
            $connection->close_connection();
    }

    /**
     * Return requested database connection.
     * @param string $connectionName
     * @return DatabaseConnector|false
     */
    public function &get_databaseConnection(string $connectionName='Main'): DatabaseConnector|false {
        if (isset($this->openedDBConnections[$connectionName]))
            return $this->openedDBConnections[$connectionName];
        return $this->falseRef;
    }

    /**
     * Load main database connection.
     * @return void
     */
    public function load_mainDatabaseConnection(): void {
        /* Check database is already loaded */
        if (!is_null($this->databaseConnection))
            return;

        /* Initialise database configuration */
        $this->initialise_mainDatabase();

        /* Try to connect */
        if (!$this->databaseConnection->open_connection()) {
            /* Throw a fatal error */

        }

        /* Select database */
        if (!$this->databaseConnection->select_database()) {
            /* Throw a fatal error */

        }
    }

    /**
     * Initialise main database object.
     * @return void
     */
    public function initialise_mainDatabase(): void {
        /* Load database configuration */
        $this->load_configuration('Database');

        /* Build connection object */
        $this->databaseConnection = new DatabaseConnector(array(
            'Driver'        => $this->get_configValue('Database_Driver'),
            'Host'          => $this->get_configValue('Database_Host'),
            'Port'          => $this->get_configValue('Database_Port'),
            'Login'         => $this->get_configValue('Database_Login'),
            'Password'      => $this->get_configValue('Database_Password'),
            'Name'          => $this->get_configValue('Database_Name'),
            'Charset'       => $this->get_configValue('Database_Charset'),
            'TablePrefix'   => $this->get_configValue('Database_TablePrefix'),
        ), 'Main');
    }
}
?>
