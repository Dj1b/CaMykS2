<?php
/**
 * @brief Plugin object.
 * <br />Parent object for Component, Module, Template, Theme.
 * @details Engine / Object Library
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre24
 * @date Creation: Nov 2019
 * @date Modification: Nov 2026
 * @copyright 2019 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2;

/**
 * Plugin class.
 */
abstract class Plugin extends CaMykSLibrary {
    /**
     * @var string $pluginStatus
     * @brief Plugin status.
     */
    protected string $pluginStatus = 'initiated';

    /**
     * @var string $pluginVersion
     * @brief Plugin version.
     */
    protected string $pluginVersion = '1.0';

    /**
     * @var string $installedVersion
     * @brief Plugin installed version in database.
     */
    protected string $installedVersion = '';

    /**
     * @var string $pluginType
     * @brief Plugin type, values are "Component", "Module", "Template", "Theme", "Utility".
     */
    protected string $pluginType;

    /**
     * @var string|null $pluginLocation
     * @brief Plugin location, values are "Website", "Shared", "System".
     */
    protected ?string $pluginLocation;

    /**
     * @var string|null $pluginPackage
     * @brief Plugin package.
     */
    protected ?string $pluginPackage;

    /**
     * @var string $pluginFolder
     * @brief Plugin folder path.
     */
    protected string $pluginFolder;

    /**
     * @var string $pluginPath
     * @brief Plugin path.
     */
    protected string $pluginPath;

    /**
     * @var string $pluginFullPath
     * @brief Plugin full path.
     */
    protected string $pluginFullPath;

    /**
     * @var array $pluginDependencies
     * @brief Plugin list of dependencies, including version and necessity (mandatory / recommended / optional).
     */
    protected array $pluginDependencies = array();

    /**
     * @var array $pluginExtensions
     * @brief List of plugin which it provides an extension.
     */
    protected array $pluginExtensions = array();

    /**
     * @var boolean $hasConfiguration
     * @brief Plugin has a configuration.
     */
    protected bool $hasConfiguration = false;

    /**
     * @var Object|null $configuration
     * @brief Configuration library.
     */
    protected mixed $configuration = null;

    /**
     * @var string $selectedLayout
     * @brief Currently selected layout to be displayed in display method.
     */
    protected string $selectedLayout = '';

    /**
     * @var array $styleFiles.
     * @brief List of styles to be attached in site mode.
     * @note Style files are indicated like "file.js" => "media and condition"
     * @note Optionaly, version can be added to file name like "file.js?v=1.0.0"
     */
    protected array $styleFiles = array();

    /**
     * @var array $adminStyleFiles.
     * @brief List of styles to be attached in admin mode.
     * @note Style files are indicated like "file.js" => "media and condition"
     * @note Optionaly, version can be added to file name like "file.js?v=1.0.0"
     */
    protected array $adminStyleFiles = array();

    /**
     * Class constructor.
     * @param string $location
     * @return void
     */
    public function __construct(?string $location=null) {
        parent::__construct();

        /* Save plugin location */
        $this->pluginLocation = $location;
    }

    /* Mark: System methods */

    /**
     * Load plugin.
     * @return void
     */
    protected function load(): void {
        /* Check is already loaded */
        if ($this->pluginStatus === 'loaded')
            return;

        /* Set location and path */
        $this->define_locationAndPath();

        /* Check plugin dependencies */
        $this->check_dependencies();

        /* Load plugin configuration */
        if ($this->has_configuration())
            $this->load_configuration();

        /* Load plugin data */
        $this->load_data();

        /* Set module as loaded */
        $this->pluginStatus = 'loaded';
    }

    /**
     * Load plugin data.
     * @return void
     */
    protected function load_data(): void {
        /* To be override by PluginType libraries or plugin themselves */
    }

    /**
     * Install plugin.
     * @return boolean success
     */
    public function install(): bool {
        global $CaMykS;

        /* Load plugin if required */
        $this->load();

        /* Check for configuration installation */
        if ($this->has_configuration() and !$this->configuration->save()) {
            /* Add error */

            /* Return failure */
            return false;
        }

        /* Return success */
        return true;
    }

    /**
     * Uninstall plugin.
     * @return boolean success
     */
    public function uninstall(): bool {
        global $CaMykS;

        /* Load plugin if required */
        $this->load();

        /* Check for configuration installation */
        if ($this->has_configuration() and !$this->configuration->delete()) {
            /* Add error */

            /* Return failure */
            return false;
        }

        /* Return success */
        return true;
    }

    /**
     * Update plugin.
     * @param string $installedVersion
     * @return boolean success
     */
    public function update(string $installedVersion): bool {
        /* To be overridden by plugin implementations if migrations are required */
        return true;
    }

    /**
     * Check plugin installation.
     * @return boolean result.
     */
    public function is_installed(): bool {
        return true;
    }

    /**
     * Check plugin activation.
     * @return boolean result.
     */
    public function is_enabled(): bool {
        global $CaMykS;

        /* Load plugin manager */
        $pluginManager = $CaMykS->get_module('SystemPluginManager');

        /* Return plugin manager answer */
        return $pluginManager->is_pluginEnabled($this->libraryName);
    }

    /**
     * Check plugin availability.
     * @return boolean result.
     */
    public function is_available(): bool {
        return ($this->is_installed() and $this->is_enabled());
    }

    /* Mark: Main methods */

    /**
     * Initialise plugin.
     * @param array $params
     * @return void
     */
    public function initialise(array $params=array()): void {
        /* Load plugin */
        $this->load();

        /* Merge params */
        $this->update_params($params);
    }

    /**
     * Display plugin.
     * @return boolean success
     */
    public function display(): bool {
        return $this->load_layout($this->selectedLayout);
    }

    /* Mark: Location related methods */

    /**
     * Set up plugin location value and path.
     * @return void
     */
    private function define_locationAndPath(): void {
        global $CaMykS;

        /* Load type folder */
        $typeFolder = $this->get_typeFolder();

        /* Define plugin folder */
        $this->pluginFolder = $typeFolder.'/'.$this->libraryName.'/';
        $this->pluginPath = 'Plugins/'.$this->pluginFolder;

        /* Search plugin if location is not defined */
        if (is_null($this->pluginLocation)) {
            if (__FILE__ == $CaMykS->get_engineFileFullPath($this->pluginPath.$this->libraryName.CAMYKS_LIBRARYEXTENSION))
                $this->pluginLocation = 'Shared';
            elseif (__FILE__ == $CaMykS->get_engineFileFullPath('Core/'.$this->pluginPath.$this->libraryName.CAMYKS_LIBRARYEXTENSION))
                $this->pluginLocation = 'System';
            elseif ($CaMykS->get_websiteFileFullPath($this->pluginPath.$this->libraryName.CAMYKS_LIBRARYEXTENSION))
                $this->pluginLocation = 'Website';
            else {
                /* Plugin not found throw fatal error */
                $CaMykS->trigger_error('Core', 0, 'Plugin '.$this->libraryName.' not found.', '', __FILE__, __LINE__, true);
            }
        }

        /* Define plugin full path */
            switch ($this->pluginLocation) {
                case 'Shared'   : $this->pluginFullPath = $CaMykS->get_engineFileFullPath($this->pluginPath); break;
                case 'System'   : $this->pluginFullPath = $CaMykS->get_engineFileFullPath('Core/'.$this->pluginPath); break;
                case 'Website'  : $this->pluginFullPath = $CaMykS->get_websiteFileFullPath($this->pluginPath); break;
            }
    }

    /**
     * Return plugin type folder.
     * @return string
     */
    protected function get_typeFolder(): string {
        if (strtolower($this->pluginType) === 'utility')
            return 'Utilities';
        return ucwords(strtolower($this->pluginType.'s'));
    }

    /* Mark: Data related methods */

    /**
     * Return plugin version.
     * @return string
     */
    public function get_version(): string {
        return $this->pluginVersion;
    }

    /**
     * Return plugin installed version.
     * @return string
     */
    public function get_installedVersion(): string {
        return $this->installedVersion;
    }

    /**
     * Set plugin installed version.
     * @param string $version
     * @return void
     */
    public function set_installedVersion(string $version): void {
        $this->installedVersion = $version;
    }

    /**
     * Return plugin location.
     * @return string|null
     */
    public function get_location(): ?string {
        return $this->pluginLocation;
    }

    /**
     * Return plugin package.
     * @return string|null
     */
    public function get_package(): ?string {
        return $this->pluginPackage;
    }

    /* Mark: Libraries related methods */

    /**
     * Load library file.
     * @param string $library
     * @return boolean success
     */
    protected function load_library(string $library=''): bool {
        global $CaMykS;

        /* ensure plugin full path is defined */
        if (!isset($this->pluginFullPath))
            $this->define_locationAndPath();

        /* build file path */
        $filePath = $this->pluginFullPath.'/Libraries/'.str_replace('\\', '/', $library).CAMYKS_LIBRARYEXTENSION;

        /* load file if exists */
        if (file_exists($filePath))
            return ((require_once($filePath)) == true);
        return false;
    }

    /* Mark: Configuration related methods */

    /**
     * Check plugin has a configuration.
     * @return boolean result
     */
    public function has_configuration(): bool {
        return $this->hasConfiguration;
    }

    /**
     * Load plugin configuration.
     * @return mixed
     */
    public function load_configuration(): mixed {
        if (!is_null($this->configuration))
            return true;

        /* Load plugin configuration */
        $this->load_library('Configuration');

        /* Create and check full library name */
        $libraryFullName = $this->libraryNamespace.'\\Configuration';
        if (!class_exists($libraryFullName))
            $libraryFullName = $this->libraryNamespace.'\\'.$this->libraryName.'Configuration';

        if (!class_exists($libraryFullName)) {
            /* Log error */
            /* @TODO */

            /* Return failure */
            return false;
        }

        /* Create new configuration object from library */
        $this->configuration = new $libraryFullName($this);
        return true;
    }

    /**
     * Install plugin configuration.
     * @return boolean success
     */
    public function install_configuration(): bool {
        /* Check plugin has configuration */
        if (!$this->has_configuration())
            return true;

        /* Check plugin is already installed */
        if ($this->is_installed())
            return true;

        /* Load plugin configuration if required */
        $this->load_configuration();

        /* Save configuration */
        return $this->configuration->save();
    }

    /**
     * Return configuration value.
     * @param string $name
     * @param string $language
     * @param mixed $default
     * @return mixed
     */
    public function get_configValue(string $name, ?string $language=null, mixed $default=null): mixed {
        /* Check for plugin configuration */
        if ($this->has_configuration()) {
            /* Load configuration if required */
            if ($this->configuration === null)
                $this->load_configuration();

            /* Load configuration */
            if (is_null($language))
                $value = $this->configuration->$name;
            else
                $value = $this->configuration->get_value($name, $language);

            /* Return value if defined */
            if ($value !== null)
                return $value;
        }

        /* Return configuration value from CaMykS */
        return $this->get_engineConfigValue($name, $default);
    }

    /* Mark: Management related methods */

    /* Mark: Extensions related methods */

    /* Mark: Dependencies related methods */

    /**
     * Check Plugin dependencies.
     * @return void
     */
    protected function check_dependencies(): void {

    }

    /* Mark: Request mode methods */

    /* Mark: Locales related methods */

    /**
     * Check if locale exists.
     * @param string $locale
     * @return boolean result
     */
    public function check_locale(string $locale=''): bool {
        global $CaMykS;

        /* Load plugin locales in CaMykS */
        if (!$this->load_locales())
            return false;

        /* Check locale in CaMykS object */
        return $CaMykS->check_locale($locale, $this->libraryName);
    }

    /**
     * Return locale.
     * @param string $locale
     * @param mixed $data
     * @return string
     */
    public function get_locale(string $locale='', mixed $data=null): string {
        global $CaMykS;

        /* Load plugin locales in CaMykS */
        $this->load_locales();

        /* Return locale from CaMykS object */
        return $CaMykS->get_locale($locale, $this->libraryName, $data);
    }

    /**
     * Load library locales.
     * @param string $folder
     * @param string $language
     * @return boolean success
     */
    public function load_locales(string $folder='', ?string $language=null): bool {
        global $CaMykS;

        /* Ensure plugin full path is defined */
        if (!isset($this->pluginFullPath))
            $this->define_locationAndPath();

        /* Load locales in plugin folder */
        return $CaMykS->load_locales($this->pluginFullPath.'/Locales'.($folder != '' ? '/'.$folder : ''), $this->libraryName, $language);
    }

    /**
     * Return available locale languages for plugin.
     * @param string $folder
     * @return array
     */
    public function get_availableLocaleLanguages(string $folder=''): array {
        /* Load file list */
        $files = glob($this->pluginPath.'Locales'.($folder != '' ? '/'.$folder : '').'/*');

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

    /* Mark: Files related methods */

    /**
     * Return file path, allowing file overriding.
     * @param string $filePath
     * @return string|false
     */
    public function get_filePath(string $filePath): string|false {
        global $CaMykS;

        /* Ensure plugin path is defined */
        if (!isset($this->pluginPath))
            $this->define_locationAndPath();

        /* Complete file path */
        $filePath = $this->pluginPath.$filePath;

        /* Remove QueryString for versioned files */
        $f = explode('?', $filePath);
        $filePath = $f[0];

        /* Check in website folder */
        if ($CaMykS->check_websiteFileExists($filePath))
            return $CaMykS->get_websiteFileFullPath($filePath);

        /* Check plugin is located in website folder */
        if ($this->pluginLocation == 'Website')
            return false;

        /* Check in shared folder */
        if ($CaMykS->check_engineFileExists($filePath))
            return $CaMykS->get_engineFileFullPath($filePath);

        /* Check plugin is located in shared folder */
        if ($this->pluginLocation == 'Shared')
            return false;

        /* Check in system folder */
        if ($CaMykS->check_engineFileExists('Core/'.$filePath))
            return $CaMykS->get_engineFileFullPath('Core/'.$filePath);

        /* File not found, return default value */
        return '';
    }

    /**
     * Return file URL, allowing file overriding.
     * @param string $file
     * @param string $URLMode
     * @return string|false
     */
    public function get_fileURL(string $file, ?string $URLMode=null): string|false {
        global $CaMykS;

        /* Keep back QueryString for versioned files */
        $f = explode('?', $file);
        if (count($f) == 2) {
            $file = $f[0];
            $queryString = '?'.$f[1];
        } else {
            $queryString = '';
        }

        /* Ensure plugin path is defined */
        if (!isset($this->pluginPath))
            $this->define_locationAndPath();

        /* Complete file path */
        $filePath = $this->pluginPath.$file;
        $file = $this->pluginFolder.$file;

        /* Check in website folder */
        if ($CaMykS->check_websiteFileExists($filePath))
            return $CaMykS->get_websiteFileURL($file.$queryString, $URLMode);

        /* Check plugin is located in website folder */
        if ($this->pluginLocation == 'Website')
            return false;

        /* Check in shared folder */
        if ($CaMykS->check_engineFileExists($filePath))
            return $CaMykS->get_sharedPluginFileURL($file.$queryString, $URLMode);

        /* Check plugin is located in shared folder */
        if ($this->pluginLocation == 'Shared')
            return false;

        /* Check in system folder */
        if ($CaMykS->check_engineFileExists('Core/'.$filePath))
            return $CaMykS->get_corePluginFileURL($file.$queryString, $URLMode);

        /* File not found, return default value */
        return '';
    }

    /**
     * Return admin mode link.
     * @param array $params
     * @param string|null $URLMode
     * @return string
     */
    public function get_adminLink(array $params=array(), ?string $URLMode=null): string {
        global $CaMykS;
        return $CaMykS->get_adminLink($this->libraryName, $params, $URLMode);
    }

    /**
     * Load file.
     * @param string $filePath
     * @return boolean result
     */
    public function load_file(string $filePath): bool {
        $filePath = $this->get_filePath($filePath);
        if ($filePath == '' or $filePath === false)
            return false;
        require $filePath;
        return true;
    }

    /**
     * Return data file path.
     * @param string $filePath
     * @return string
     */
    public function get_dataFilePath(string $filePath): string {
        global $CaMykS;
        return $CaMykS->get_websiteDataFileFullPath('/'.$this->libraryName.'/'.$filePath);
    }

    /**
     * Create data file path.
     * @param string $filePath
     * @return boolean success
     */
    public function create_dataFilePath(string $filePath): bool {
        global $CaMykS;
        return $CaMykS->create_websiteDataFileFullPath('/'.$this->libraryName.'/'.$filePath);
    }

    /* Mark: Layout related methods */

    /**
     * Update selected layout.
     * @param string $layout
     * @return void
     */
    protected function update_selectedLayout(string $layout=''): void {
        $this->selectedLayout = $layout;
    }

    /**
     * Load layout file.
     * @param string $file
     * @return boolean result
     */
    protected function load_layout(string $file): bool {
        return $this->load_file('Layouts/'.$file.CAMYKS_LAYOUTEXTENSION);
    }

    /* Mark: Javascript related methods */

    /**
     * Attach a javascript file to HTML page.
     * @param string $file
     * @param array $params
     * @param string $URLMode
     * @return void
     */
    protected function add_JSFile(string $file, array $params=array(), ?string $URLMode=null): void {
        global $CaMykS;
        $CaMykS->HTMLPage->add_JSFile($this->get_fileURL('Scripts/'.$file, $URLMode), $params);
    }

    /**
     * Add a script to HTML page.
     * @param string $script
     * @param boolean $unique
     * @param string $event
     * @return void
     */
    public function add_JSScript(string $script='', bool $unique=false, string $event='Main'): void {
        global $CaMykS;
        $CaMykS->HTMLPage->add_JSScript($script, $unique, $event);
    }

    /* Mark: Styles related methods */

    /**
     * Load generic styles files.
     * @return void
     */
    public function load_styleFiles(): void {
        /* Attach style files to HTML page */
        foreach ($this->styleFiles as $file => $condition)
            $this->add_styleFile($file, $condition);
    }

    /**
     * Load admin specific styles files.
     * @param string $mode
     * @return void
     */
    public function load_adminStyleFiles(string $mode = 'Attached'): void {
        if ($mode === 'Attached') {
            /* Attach admin style files to HTML page */
            foreach ($this->adminStyleFiles as $file => $condition)
                $this->add_styleFile($file, $condition);
        } elseif ($mode === 'Inserted') {
            /* Insert admin style files to HTML page */
            foreach ($this->adminStyleFiles as $file => $condition)
                $this->add_styleIncludedFile($file, $condition);
        }
    }

    /**
     * Attach a style file to HTML page.
     * @param string $file
     * @param string $condition
     * @param string $URLMode
     * @return void
     */
    protected function add_styleFile(string $file, string $condition='', ?string $URLMode=null): void {
        global $CaMykS;
        $CaMykS->HTMLPage->add_styleFile($this->get_fileURL('Styles/'.$file, $URLMode), $condition);
    }

    /**
     * Insert a style file to HTML page.
     * @param string $file
     * @param string $condition
     * @param string $URLMode
     * @return void
     */
    protected function add_styleIncludedFile(string $file, string $condition='', ?string $URLMode=null): void {
        global $CaMykS;
        $CaMykS->HTMLPage->add_styleIncludedFile($this->get_filePath('Styles/'.$file, $URLMode), $condition);
    }

    /**
     * Add a style script to HTML page.
     * @param string $script
     * @param string $condition
     * @return void
     */
    public function add_styleScript(string $script='', string $condition=''): void {
        global $CaMykS;
        $CaMykS->HTMLPage->add_styleScript($script, $condition);
    }

    /* Mark: CaMykS events related methods */

    /* Mark: CaMykS page related methods */
}
?>
