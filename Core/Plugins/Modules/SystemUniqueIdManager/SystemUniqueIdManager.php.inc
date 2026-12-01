<?php
/**
 * @brief SystemUniqueIdManager admin module.
 * <br />Module to manage unique ids.
 * @details Plugin / Module Engine
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre4
 * @date Creation: Jan 2022
 * @date Modification: Nov 2026
 * @copyright 2022 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2\Plugins\Modules\SystemUniqueIdManager;

use CaMykS2\AdminModule;

/**
 * SystemUniqueIdManager class.
 */
final class SystemUniqueIdManager extends AdminModule {
    /**
     * @var boolean $hasConfiguration
     * @brief Plugin has a configuration.
     */
    protected bool $hasConfiguration = true;

    /**
     * @var array $libraries
     * @brief List of module internal libraries name.
     */
    protected array $libraries = array('Key');

    /**
     * Class constructor.
     * @param string $location
     * @return void
     */
    public function __construct($location) {
        /* Execute parent construct */
        parent::__construct($location);
    }

    /* */

    /**
     * Return new unique id.
     * @param string $plugin
     * @param string $object
     * @param integer $objectId
     * @param array $params
     * @return mixed // unique ID on success, false on failure
     */
    public function get_newUniqueId($plugin, $object, $objectId, $params=array()): mixed {
        /* Load Key library instance */
        $key = $this->get_libraryInstance('Key');
        if ($key === false)
            return false;

        /* Check for free key or initialise new one */
        if (count($params) == 0 or !$key->load_freeItem())
            $key->initialise();

        /* Update key attributes */
        $key->Status = 2;
        $key->Plugin = $plugin;
        $key->Object = $object;
        $key->ObjectId = $objectId;
        $key->update_params($params);

        /* Save key */
        if ($key->save())
            return $key->UniqueId;

        /* Unique key not generated, return failure */
        return false;
    }

    /* Mark: Admin control panel methods */

    /**
     * Return button for admin control panel.
     * @return false|array
     */
    public function get_adminControlPanelButton(): false|array {
        return array(
            'title'         => $this->get_locale('PluginTitle'),
            'description'   => $this->get_locale('PluginDesc'),
            'icon'          => $this->get_fileURL('Identity/Icon.svg'),
            'category'      => 'tools',
        );
    }
}
?>
